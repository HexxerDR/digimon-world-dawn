/* Overlay 13, one source file, made from the slice list_screens_022a5f00.c (tw1) and
 * src\ov13\func_<ADDR>.c: 50 functions 0x022A4CA0-0x022AA52C. Three screens that move an entry between a list on the left
 * and one on the right: a Digimon's four moves and the moves in stock (0x022A4CA0-0x022A662C), the farm goods (0x022A6D18-
 * 0x022A8544), and a third list (0x022A85D0-0x022A94B4); then two tasks that open them (0x022A9E74-0x022AA4A8).
 *   .rodata 0x022AA52C-0x022AB1E0   the unit string of 0x022A8C44, the "???" of 0x022A5F00, the number template of
 *                                   0x022A74DC, the names of 0x022A8C44, the text table
 *   .data   0x022AB1E0-0x022AB9C0, .bss 0x022AB9C0-0x022AC300
 * Built with -ipa file: only then are the tables sorted by size over the whole file, as in the ROM. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/structs_c.h"
#include "shared/globals_b.h"
#include "shared/globals_d.h"

/* record of a Digimon, 0x164 bytes: the parts of DigimonData (globals.h) read here. Its own type, because this file cannot
 * include globals.h (see Save below) */
typedef struct {
    s32 id;                 /* 0x00: 0 = none */
    s32 kind;               /* 0x04 */
    u16 name[9];            /* 0x08 */
    u8 pad1a[0x3a];
    u16 moves[7];           /* 0x54 */
} Mon;

typedef struct {
    u8 pad0[0x1c];
    u8 topPal[0x18];        /* 0x1c */
    u8 subPal[0x18];        /* 0x34 */
    s32 topBg;              /* 0x4c */
    u8 pad50[4];
    s32 subBg;              /* 0x54 */
    u8 pad58[4];
    Mon *mon;               /* 0x5c */
    u16 phase;              /* 0x60 */
    u16 state;              /* 0x62: 0 = left list, 1 = right list, 2 = swap */
    u8 pad64[2];
    u16 stock[7];           /* 0x66 */
    u16 known[7];           /* 0x74 */
    u16 knownCount;         /* 0x82 */
    u16 ids[5];             /* 0x84 */
    u16 done;               /* 0x8e */
    u8 left;                /* 0x90: chosen row of the left list */
    u8 right;               /* 0x91: chosen row of the right list */
    u8 win[6];              /* 0x92 */
    s8 font[6];             /* 0x98 */
    s8 subFont;             /* 0x9e */
    s8 topFont;             /* 0x9f */
    u8 pada0[2];
    u16 opened;             /* 0xa2: bit n = window n exists */
    u8 leftCount;           /* 0xa4 */
    u8 rightCount;          /* 0xa5 */
    u8 top;                 /* 0xa6: first row shown on the right */
    u8 topMax;              /* 0xa7 */
    u8 pada8[2];
    u16 walk;               /* 0xaa: state of 0x022A542C */
} Work;

typedef struct {
    u16 kind;               /* 0x00 */
    s32 x;                  /* 0x04 */
    s32 y;                  /* 0x08 */
    s8 font;                /* 0x0c */
    s32 cx;                 /* 0x10 */
    s32 cy;                 /* 0x14 */
    s32 w;                  /* 0x18 */
    s32 h;                  /* 0x1c */
    u16 unk20;              /* 0x20 */
    u16 unk22;              /* 0x22 */
    u16 unk24;              /* 0x24 */
    u16 unk26;              /* 0x26 */
    u16 unk28;              /* 0x28 */
    s32 unk2c;              /* 0x2c */
} WindowParam;

/* one entry of the third screen's lists: the 0x14-byte records of Save.items. The goods lists hold ItemSlot (shared) */
typedef struct {
    s32 uid;
    u16 id;
    u16 pad;
    u32 rest[3];
} Entry;

/* The save block, only the parts read here. Its own type instead of SaveData of globals.h, because the bag is declared without
 * a length: with [99] 022A8544 gets two words in another order. Allowed by the owner for this file only */
typedef struct {
    u8 pad0[0x3c14];
    Entry items[50];        /* 0x3c14 */
    u8 pad3ffc[0x90];
    ItemSlot bag[];         /* 0x408c: 99 of them */
} Save;
extern Save g_021357C8;

typedef struct {
    u16 type;
    u8 pad2[8];
    s16 power;              /* 0x0a */
} Info;

typedef struct {
    u16 ch[2];
} Str2;

/* sprite of the list that 020CC4C8 takes */
typedef struct {
    u16 id;                 /* 0x00 */
    s16 x;
    s16 y;
    u16 unk6;
    u16 unk8;
    u16 anim;               /* 0x0a */
    u16 unkC;
    u16 sub;                /* 0x0e: 0 = main screen, 1 = sub screen */
} Sprite;

/* touch area as 02055D70 reads it: left, top, right, bottom */
typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Area;

/* the walking Digimon of 0x022A542C */
typedef struct {
    u16 id;
    s32 x;
    s32 timer;
} Walker;

/* the task objects of 0x022A9EF4 (0x022A9E74) and 0x022AA040 (0x022A9FC4) */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    s32 state;              /* 0x1c */
    s32 delay;              /* 0x20 */
    u16 unk24;
    u8 fade;                /* 0x26 */
    u8 pad27[5];
    u16 item;               /* 0x2c */
} ShowTask;

typedef struct {
    u8 pad0[0x10];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    s32 state;              /* 0x1c */
    s32 delay;              /* 0x20 */
    u16 flags;              /* 0x24 */
    u8 fade;                /* 0x26 */
    u8 pad27;
    s32 slot;               /* 0x28 */
    u16 list[7];            /* 0x2c */
    u16 pad3a;
    s32 count;              /* 0x3c */
} LearnTask;

void func_ov13_022A4CA0(Work *p, Mon *mon);
void func_ov13_022A4F5C(Work *p);
void func_ov13_022A4FAC(Work *p);
void func_ov13_022A5414(Work *p);
void func_ov13_022A5420(Work *p);
void func_ov13_022A542C(Work *p);
void func_ov13_022A570C(Work *p);
void func_ov13_022A5808(Work *p, u16 id, s32 right);
void func_ov13_022A590C(Work *p, s32 right);
void func_ov13_022A5A24(Work *p, s32 mode);
void func_ov13_022A5BC0(Work *p);
void func_ov13_022A5C1C(Work *p, s32 right);
void func_ov13_022A5D94(Work *p, s32 right);
void func_ov13_022A5EA4(Work *p);
void func_ov13_022A5F00(Work *p, u16 id, s32 right);
void func_ov13_022A6284(Work *p, s32 right);
void func_ov13_022A6468(s32 on, u8 *bits, s16 row);
s32 func_ov13_022A662C(Work *menu);
void func_ov13_022A6D18(Work *p);
void func_ov13_022A6E78(Work *p);
void func_ov13_022A6EC8(Work *p);
void func_ov13_022A7084(Work *p, s32 id, s32 right);
void func_ov13_022A718C(Work *p, s32 right);
void func_ov13_022A72AC(Work *p, s32 right);
void func_ov13_022A73C4(Work *p, s32 right);
void func_ov13_022A74DC(Work *p, s32 id, s32 right);
void func_ov13_022A7778(Work *p, s32 right);
u16 func_ov13_022A7A2C(u32 id);
void func_ov13_022A7A7C(Work *p);
s32 func_ov13_022A7B78(Work *p);
void func_ov13_022A8544(void);
void func_ov13_022A85D0(Work *p);
void func_ov13_022A8848(Work *p);
void func_ov13_022A8898(Work *p);
void func_ov13_022A8A1C(Work *p, s32 id, s32 right);
void func_ov13_022A8B24(Work *p, s32 right);
void func_ov13_022A8C44(Work *p, s32 id, s32 right);
void func_ov13_022A905C(Work *p, s32 page);
void func_ov13_022A9334(Work *p, s32 right);
void func_ov13_022A93C0(Work *p, s32 right);
long func_ov13_022A94B4(Work *p);
void func_ov13_022A9E74(u8 fade, u16 item);
void func_ov13_022A9EC8(void);
void func_ov13_022A9EF4(void);
void func_ov13_022A9FC4(u8 fade);
void func_ov13_022AA010(void);
void func_ov13_022AA040(void);
s32 func_ov13_022AA410(void);
s32 func_ov13_022AA464(s32 id);
s32 func_ov13_022AA4A8(s32 slot, s32 move);

/* overlay 0 */
void func_022034D0(void);
void func_022036F4(void);
void func_021FEE9C(void);

/* .rodata 0x022AA55C: the overlay's text table, 79 distances and then the texts (generated from the ROM) */
const u8 data_022AA55C[0xc64] __attribute__((aligned(4))) = {
    0x3c, 0x01, 0x00, 0x00, 0x54, 0x01, 0x00, 0x00, 0x94, 0x01, 0x00, 0x00, 0xd4, 0x01, 0x00, 0x00, 0x16, 0x02, 0x00, 0x00, 0x62, 0x02, 0x00, 0x00,
    0xac, 0x02, 0x00, 0x00, 0xf2, 0x02, 0x00, 0x00, 0x3c, 0x03, 0x00, 0x00, 0x88, 0x03, 0x00, 0x00, 0xc0, 0x03, 0x00, 0x00, 0xde, 0x03, 0x00, 0x00,
    0x6e, 0x04, 0x00, 0x00, 0xb2, 0x04, 0x00, 0x00, 0x04, 0x05, 0x00, 0x00, 0x80, 0x05, 0x00, 0x00, 0xd6, 0x05, 0x00, 0x00, 0x28, 0x06, 0x00, 0x00,
    0x7a, 0x06, 0x00, 0x00, 0xd4, 0x06, 0x00, 0x00, 0x1a, 0x07, 0x00, 0x00, 0x6c, 0x07, 0x00, 0x00, 0x78, 0x07, 0x00, 0x00, 0x8e, 0x07, 0x00, 0x00,
    0x9e, 0x07, 0x00, 0x00, 0xba, 0x07, 0x00, 0x00, 0xc4, 0x07, 0x00, 0x00, 0xda, 0x07, 0x00, 0x00, 0xf2, 0x07, 0x00, 0x00, 0xfe, 0x07, 0x00, 0x00,
    0x06, 0x08, 0x00, 0x00, 0x0c, 0x08, 0x00, 0x00, 0x4e, 0x08, 0x00, 0x00, 0x56, 0x08, 0x00, 0x00, 0x5c, 0x08, 0x00, 0x00, 0xb4, 0x08, 0x00, 0x00,
    0x0e, 0x09, 0x00, 0x00, 0x64, 0x09, 0x00, 0x00, 0x7a, 0x09, 0x00, 0x00, 0x8e, 0x09, 0x00, 0x00, 0x9c, 0x09, 0x00, 0x00, 0xb2, 0x09, 0x00, 0x00,
    0xcc, 0x09, 0x00, 0x00, 0xd2, 0x09, 0x00, 0x00, 0xd8, 0x09, 0x00, 0x00, 0xe6, 0x09, 0x00, 0x00, 0xf2, 0x09, 0x00, 0x00, 0xfe, 0x09, 0x00, 0x00,
    0x08, 0x0a, 0x00, 0x00, 0x20, 0x0a, 0x00, 0x00, 0x30, 0x0a, 0x00, 0x00, 0x3a, 0x0a, 0x00, 0x00, 0x4e, 0x0a, 0x00, 0x00, 0x5c, 0x0a, 0x00, 0x00,
    0x6c, 0x0a, 0x00, 0x00, 0x7a, 0x0a, 0x00, 0x00, 0x8c, 0x0a, 0x00, 0x00, 0x98, 0x0a, 0x00, 0x00, 0xa6, 0x0a, 0x00, 0x00, 0xbc, 0x0a, 0x00, 0x00,
    0xd2, 0x0a, 0x00, 0x00, 0xe8, 0x0a, 0x00, 0x00, 0xfe, 0x0a, 0x00, 0x00, 0x14, 0x0b, 0x00, 0x00, 0x2a, 0x0b, 0x00, 0x00, 0x40, 0x0b, 0x00, 0x00,
    0x56, 0x0b, 0x00, 0x00, 0x6c, 0x0b, 0x00, 0x00, 0x82, 0x0b, 0x00, 0x00, 0x98, 0x0b, 0x00, 0x00, 0xaa, 0x0b, 0x00, 0x00, 0xbc, 0x0b, 0x00, 0x00,
    0xd4, 0x0b, 0x00, 0x00, 0xe8, 0x0b, 0x00, 0x00, 0xfc, 0x0b, 0x00, 0x00, 0x10, 0x0c, 0x00, 0x00, 0x22, 0x0c, 0x00, 0x00, 0x36, 0x0c, 0x00, 0x00,
    0x4c, 0x0c, 0x00, 0x00, 0x32, 0x00, 0x3e, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x2c, 0x00, 0x3e, 0x00, 0x47, 0x00,
    0x4e, 0x00, 0xff, 0xff, 0x22, 0x00, 0x48, 0x00, 0x47, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0x4b, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x23, 0x00, 0x42, 0x00,
    0x40, 0x00, 0x42, 0x00, 0x46, 0x00, 0x48, 0x00, 0x47, 0x00, 0x00, 0x00, 0x4e, 0x00, 0x4c, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0x00, 0x00,
    0x4c, 0x00, 0x3c, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x3a, 0x00, 0x4d, 0x00, 0x3a, 0x00, 0xff, 0xff, 0x23, 0x00, 0x42, 0x00,
    0x40, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x48, 0x00, 0x45, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x48, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x3d, 0x00,
    0x3e, 0x00, 0x40, 0x00, 0x3e, 0x00, 0x47, 0x00, 0x3e, 0x00, 0x4b, 0x00, 0x3a, 0x00, 0x4d, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x23, 0x00, 0x42, 0x00,
    0x40, 0x00, 0x42, 0x00, 0x46, 0x00, 0x48, 0x00, 0x47, 0x00, 0xff, 0xff, 0x23, 0x00, 0x2d, 0x00, 0x20, 0x00, 0x00, 0x00, 0x23, 0x00, 0x42, 0x00,
    0x40, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x48, 0x00, 0x45, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x48, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x20, 0x00,
    0x4b, 0x00, 0x46, 0x00, 0x48, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x48, 0x00, 0x45, 0x00,
    0x4f, 0x00, 0x3e, 0x00, 0xff, 0xff, 0x32, 0x00, 0x3e, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x23, 0x00, 0x42, 0x00,
    0x40, 0x00, 0x42, 0x00, 0x46, 0x00, 0x48, 0x00, 0x47, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00,
    0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x48, 0x00,
    0x45, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0x00, 0x00, 0xff, 0xff, 0x32, 0x00, 0x3e, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0x00, 0x00,
    0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x46, 0x00, 0x48, 0x00, 0x47, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x23, 0x00,
    0x2d, 0x00, 0x20, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x48, 0x00, 0x45, 0x00, 0x4f, 0x00, 0x3e, 0x00,
    0x00, 0x00, 0x50, 0x00, 0x42, 0x00, 0x4d, 0x00, 0x41, 0x00, 0xff, 0xff, 0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x46, 0x00, 0x48, 0x00,
    0x47, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x3f, 0x00, 0x4d, 0x00, 0x3e, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x3b, 0x00, 0x3e, 0x00, 0x42, 0x00, 0x47, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x23, 0x00, 0x2d, 0x00, 0x20, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x48, 0x00,
    0x45, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0xff, 0xff, 0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x46, 0x00, 0x48, 0x00, 0x47, 0x00,
    0x00, 0x00, 0x3a, 0x00, 0x3f, 0x00, 0x4d, 0x00, 0x3e, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x3b, 0x00, 0x3e, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00,
    0x00, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x46, 0x00, 0x48, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x4f, 0x00,
    0x48, 0x00, 0x45, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0xff, 0xff, 0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x46, 0x00, 0x48, 0x00,
    0x47, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x3f, 0x00, 0x4d, 0x00, 0x3e, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x3b, 0x00, 0x3e, 0x00, 0x42, 0x00, 0x47, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x46, 0x00, 0x48, 0x00, 0x4b, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x3e, 0x00, 0x40, 0x00, 0x3e, 0x00,
    0x47, 0x00, 0x3e, 0x00, 0x4b, 0x00, 0x3a, 0x00, 0x4d, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0xff, 0xff, 0x23, 0x00, 0x2d, 0x00, 0x20, 0x00, 0x00, 0x00,
    0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x48, 0x00, 0x45, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0x00, 0x00, 0xf0, 0xff, 0x00, 0x00,
    0x5b, 0x00, 0x00, 0x00, 0xf1, 0xff, 0x00, 0x00, 0x42, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0xf2, 0xff, 0x14, 0x00, 0xff, 0xff,
    0x32, 0x00, 0x3e, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x24, 0x00,
    0x40, 0x00, 0x40, 0x00, 0xff, 0xff, 0x22, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x0e, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3a, 0x00,
    0x4b, 0x00, 0x47, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x52, 0x00, 0x00, 0x00, 0x47, 0x00, 0x3e, 0x00, 0x50, 0x00, 0x00, 0x00, 0x4c, 0x00,
    0x44, 0x00, 0x42, 0x00, 0x45, 0x00, 0x45, 0x00, 0x4c, 0x00, 0x00, 0x00, 0xfd, 0xff, 0x23, 0x00, 0x48, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00,
    0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x50, 0x00,
    0x3a, 0x00, 0x49, 0x00, 0x00, 0x00, 0x50, 0x00, 0x42, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x00, 0x00, 0x3e, 0x00,
    0x4a, 0x00, 0x4e, 0x00, 0x42, 0x00, 0x49, 0x00, 0x49, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x44, 0x00, 0x42, 0x00, 0x45, 0x00,
    0x45, 0x00, 0x14, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00,
    0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x47, 0x00, 0x00, 0x00,
    0x3a, 0x00, 0x00, 0x00, 0x47, 0x00, 0x3e, 0x00, 0x50, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x44, 0x00, 0x42, 0x00, 0x45, 0x00, 0x45, 0x00, 0x14, 0x00,
    0xff, 0xff, 0x23, 0x00, 0x48, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00,
    0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x3b, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x3d, 0x00, 0x48, 0x00, 0x47, 0x00, 0x00, 0x00,
    0x3a, 0x00, 0x45, 0x00, 0x45, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x3e, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x44, 0x00,
    0x42, 0x00, 0x45, 0x00, 0x45, 0x00, 0x4c, 0x00, 0x14, 0x00, 0xff, 0xff, 0x38, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x3c, 0x00, 0x3a, 0x00,
    0x47, 0x00, 0x0e, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x41, 0x00, 0x48, 0x00, 0x45, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x45, 0x00, 0x45, 0x00,
    0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x4a, 0x00, 0x4e, 0x00, 0x42, 0x00, 0x49, 0x00, 0x46, 0x00, 0x3e, 0x00,
    0x47, 0x00, 0x4d, 0x00, 0xfd, 0xff, 0x36, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x45, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00,
    0x00, 0x00, 0x45, 0x00, 0x42, 0x00, 0x44, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x48, 0x00, 0x4b, 0x00,
    0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x3e, 0x00, 0x46, 0x00, 0x14, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00, 0x00, 0x00, 0x52, 0x00,
    0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x3d, 0x00,
    0x42, 0x00, 0x4c, 0x00, 0x3c, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x3a, 0x00, 0x45, 0x00, 0x45, 0x00, 0x00, 0x00, 0x4d, 0x00,
    0x41, 0x00, 0x42, 0x00, 0x4c, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x4a, 0x00, 0x4e, 0x00, 0x42, 0x00, 0x49, 0x00, 0x46, 0x00, 0x3e, 0x00, 0x47, 0x00,
    0x4d, 0x00, 0x14, 0x00, 0xff, 0xff, 0x2f, 0x00, 0x4b, 0x00, 0x48, 0x00, 0x3c, 0x00, 0x3e, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x50, 0x00,
    0x42, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x42, 0x00, 0x4c, 0x00, 0x3c, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x3d, 0x00, 0x42, 0x00,
    0x47, 0x00, 0x40, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x42, 0x00, 0x4c, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x4a, 0x00, 0x4e, 0x00, 0x42, 0x00,
    0x49, 0x00, 0x46, 0x00, 0x3e, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x32, 0x00, 0x3e, 0x00, 0x45, 0x00, 0x3e, 0x00,
    0x3c, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x4a, 0x00, 0x4e, 0x00, 0x42, 0x00, 0x49, 0x00,
    0x46, 0x00, 0x3e, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00,
    0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4b, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x3e, 0x00, 0x42, 0x00, 0x4f, 0x00, 0x3e, 0x00,
    0xff, 0xff, 0x36, 0x00, 0x41, 0x00, 0x42, 0x00, 0x3c, 0x00, 0x41, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x4a, 0x00, 0x4e, 0x00, 0x42, 0x00, 0x49, 0x00,
    0x46, 0x00, 0x3e, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00,
    0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x49, 0x00,
    0x00, 0x00, 0x42, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x50, 0x00, 0x42, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x14, 0x00, 0xff, 0xff, 0x32, 0x00, 0x3e, 0x00,
    0x45, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x44, 0x00, 0x42, 0x00,
    0x45, 0x00, 0x45, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00,
    0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x47, 0x00, 0xff, 0xff, 0x36, 0x00, 0x41, 0x00, 0x42, 0x00,
    0x3c, 0x00, 0x41, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x44, 0x00, 0x42, 0x00, 0x45, 0x00, 0x45, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x48, 0x00, 0x00, 0x00,
    0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00,
    0x4c, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x49, 0x00, 0x00, 0x00, 0x42, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x50, 0x00, 0x42, 0x00, 0x4d, 0x00, 0x41, 0x00,
    0x14, 0x00, 0xff, 0xff, 0x32, 0x00, 0x48, 0x00, 0x4b, 0x00, 0x4d, 0x00, 0x00, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00, 0x47, 0x00, 0x0e, 0x00,
    0x4d, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x48, 0x00, 0x4b, 0x00, 0x4d, 0x00, 0xff, 0xff, 0x23, 0x00, 0x42, 0x00, 0x4c, 0x00, 0x3c, 0x00, 0x3a, 0x00,
    0x4b, 0x00, 0x3d, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00, 0x47, 0x00, 0x0e, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x3d, 0x00, 0x42, 0x00, 0x4c, 0x00,
    0x3c, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x3d, 0x00, 0xff, 0xff, 0x32, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x49, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00,
    0x47, 0x00, 0x0e, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x49, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00, 0x47, 0x00,
    0x0e, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x45, 0x00, 0x3e, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x47, 0x00, 0xff, 0xff, 0x2b, 0x00, 0x3e, 0x00, 0x3a, 0x00,
    0x4b, 0x00, 0x47, 0x00, 0xff, 0xff, 0x38, 0x00, 0x3e, 0x00, 0x4c, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00,
    0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00,
    0x00, 0x00, 0x3c, 0x00, 0x45, 0x00, 0x48, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0xfd, 0xff, 0x23, 0x00, 0x42, 0x00, 0x40, 0x00, 0x42, 0x00, 0x2b, 0x00,
    0x3a, 0x00, 0x3b, 0x00, 0x00, 0x00, 0x2f, 0x00, 0x22, 0x00, 0x14, 0x00, 0xff, 0xff, 0x38, 0x00, 0x3e, 0x00, 0x4c, 0x00, 0xff, 0xff, 0x2d, 0x00,
    0x48, 0x00, 0xff, 0xff, 0x23, 0x00, 0x48, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00,
    0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x4b, 0x00, 0x48, 0x00, 0x50, 0x00, 0x00, 0x00, 0x3a, 0x00,
    0x50, 0x00, 0x3a, 0x00, 0x52, 0x00, 0xfd, 0xff, 0x4d, 0x00, 0x41, 0x00, 0x3e, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x3a, 0x00,
    0x4b, 0x00, 0x46, 0x00, 0x00, 0x00, 0x40, 0x00, 0x48, 0x00, 0x48, 0x00, 0x3d, 0x00, 0x4c, 0x00, 0x14, 0x00, 0xff, 0xff, 0x32, 0x00, 0x3e, 0x00,
    0x45, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x41, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x3a, 0x00, 0x4b, 0x00,
    0x46, 0x00, 0x00, 0x00, 0x40, 0x00, 0x48, 0x00, 0x48, 0x00, 0x3d, 0x00, 0x4c, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00,
    0x50, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x45, 0x00, 0x3d, 0x00, 0x00, 0x00, 0x45, 0x00, 0x42, 0x00, 0x44, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x4d, 0x00,
    0x48, 0x00, 0x00, 0x00, 0x41, 0x00, 0x3a, 0x00, 0x4f, 0x00, 0x3e, 0x00, 0xff, 0xff, 0x36, 0x00, 0x41, 0x00, 0x42, 0x00, 0x3c, 0x00, 0x41, 0x00,
    0x00, 0x00, 0x3f, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x46, 0x00, 0x00, 0x00, 0x40, 0x00, 0x48, 0x00, 0x48, 0x00, 0x3d, 0x00, 0x4c, 0x00, 0x00, 0x00,
    0x3d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x52, 0x00, 0x48, 0x00, 0x4e, 0x00, 0x00, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x00, 0x00,
    0x4d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x50, 0x00, 0x3a, 0x00, 0x49, 0x00, 0x00, 0x00, 0x50, 0x00, 0x42, 0x00, 0x4d, 0x00, 0x41, 0x00,
    0x14, 0x00, 0xff, 0xff, 0x26, 0x00, 0x48, 0x00, 0x48, 0x00, 0x3d, 0x00, 0x4c, 0x00, 0x00, 0x00, 0x31, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x44, 0x00,
    0xff, 0xff, 0x23, 0x00, 0x3a, 0x00, 0x4d, 0x00, 0x3a, 0x00, 0x00, 0x00, 0x32, 0x00, 0x42, 0x00, 0x53, 0x00, 0x3e, 0x00, 0xff, 0xff, 0x24, 0x00,
    0x3f, 0x00, 0x3f, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0xff, 0xff, 0x2c, 0x00, 0x20, 0x00, 0x37, 0x00, 0x00, 0x00, 0x2f, 0x00, 0x48, 0x00,
    0x42, 0x00, 0x47, 0x00, 0x4d, 0x00, 0x4c, 0x00, 0xff, 0xff, 0x33, 0x00, 0x4b, 0x00, 0x3a, 0x00, 0x42, 0x00, 0x47, 0x00, 0x42, 0x00, 0x47, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x2f, 0x00, 0x3e, 0x00, 0x47, 0x00, 0xff, 0xff, 0x27, 0x00, 0x2f, 0x00, 0xff, 0xff, 0x2c, 0x00, 0x2f, 0x00, 0xff, 0xff,
    0x23, 0x00, 0x4b, 0x00, 0x3a, 0x00, 0x40, 0x00, 0x48, 0x00, 0x47, 0x00, 0xff, 0xff, 0x21, 0x00, 0x3e, 0x00, 0x3a, 0x00, 0x4c, 0x00, 0x4d, 0x00,
    0xff, 0xff, 0x20, 0x00, 0x4a, 0x00, 0x4e, 0x00, 0x3a, 0x00, 0x47, 0x00, 0xff, 0xff, 0x21, 0x00, 0x42, 0x00, 0x4b, 0x00, 0x3d, 0x00, 0xff, 0xff,
    0x28, 0x00, 0x47, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x3c, 0x00, 0x4d, 0x00, 0x2f, 0x00, 0x45, 0x00, 0x3a, 0x00, 0x47, 0x00, 0x4d, 0x00, 0xff, 0xff,
    0x2c, 0x00, 0x3a, 0x00, 0x3c, 0x00, 0x41, 0x00, 0x42, 0x00, 0x47, 0x00, 0x3e, 0x00, 0xff, 0xff, 0x23, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x44, 0x00,
    0xff, 0xff, 0x33, 0x00, 0x48, 0x00, 0x4d, 0x00, 0x3a, 0x00, 0x45, 0x00, 0x00, 0x00, 0x24, 0x00, 0x37, 0x00, 0x2f, 0x00, 0xff, 0xff, 0x20, 0x00,
    0x4d, 0x00, 0x4d, 0x00, 0x3a, 0x00, 0x3c, 0x00, 0x44, 0x00, 0xff, 0xff, 0x23, 0x00, 0x3e, 0x00, 0x3f, 0x00, 0x3e, 0x00, 0x47, 0x00, 0x4c, 0x00,
    0x3e, 0x00, 0xff, 0xff, 0x32, 0x00, 0x49, 0x00, 0x42, 0x00, 0x4b, 0x00, 0x42, 0x00, 0x4d, 0x00, 0xff, 0xff, 0x20, 0x00, 0x49, 0x00, 0x4d, 0x00,
    0x42, 0x00, 0x4d, 0x00, 0x4e, 0x00, 0x3d, 0x00, 0x3e, 0x00, 0xff, 0xff, 0x32, 0x00, 0x49, 0x00, 0x3e, 0x00, 0x3e, 0x00, 0x3d, 0x00, 0xff, 0xff,
    0x32, 0x00, 0x4d, 0x00, 0x4b, 0x00, 0x3e, 0x00, 0x4c, 0x00, 0x4c, 0x00, 0xff, 0xff, 0x25, 0x00, 0x4b, 0x00, 0x42, 0x00, 0x3e, 0x00, 0x47, 0x00,
    0x3d, 0x00, 0x4c, 0x00, 0x41, 0x00, 0x42, 0x00, 0x49, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00,
    0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00,
    0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00,
    0x47, 0x00, 0x40, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00,
    0x40, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00,
    0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0xff, 0xff,
    0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0xff, 0xff, 0x2d, 0x00,
    0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00,
    0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00,
    0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00, 0xff, 0xff, 0x31, 0x00, 0x24, 0x00, 0x32, 0x00, 0x00, 0x00,
    0x25, 0x00, 0x42, 0x00, 0x4b, 0x00, 0x3e, 0x00, 0xff, 0xff, 0x31, 0x00, 0x24, 0x00, 0x32, 0x00, 0x00, 0x00, 0x36, 0x00, 0x42, 0x00, 0x47, 0x00,
    0x3d, 0x00, 0xff, 0xff, 0x31, 0x00, 0x24, 0x00, 0x32, 0x00, 0x00, 0x00, 0x33, 0x00, 0x41, 0x00, 0x4e, 0x00, 0x47, 0x00, 0x3d, 0x00, 0x3e, 0x00,
    0x4b, 0x00, 0xff, 0xff, 0x31, 0x00, 0x24, 0x00, 0x32, 0x00, 0x00, 0x00, 0x36, 0x00, 0x3a, 0x00, 0x4d, 0x00, 0x3e, 0x00, 0x4b, 0x00, 0xff, 0xff,
    0x31, 0x00, 0x24, 0x00, 0x32, 0x00, 0x00, 0x00, 0x32, 0x00, 0x4d, 0x00, 0x3e, 0x00, 0x3e, 0x00, 0x45, 0x00, 0xff, 0xff, 0x31, 0x00, 0x24, 0x00,
    0x32, 0x00, 0x00, 0x00, 0x2b, 0x00, 0x42, 0x00, 0x40, 0x00, 0x41, 0x00, 0x4d, 0x00, 0xff, 0xff, 0x31, 0x00, 0x24, 0x00, 0x32, 0x00, 0x00, 0x00,
    0x23, 0x00, 0x3a, 0x00, 0x4b, 0x00, 0x44, 0x00, 0xff, 0xff, 0x31, 0x00, 0x24, 0x00, 0x32, 0x00, 0x00, 0x00, 0x24, 0x00, 0x3a, 0x00, 0x4b, 0x00,
    0x4d, 0x00, 0x41, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00,
    0x40, 0x00, 0xff, 0xff, 0x2d, 0x00, 0x48, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x3e, 0x00, 0x4d, 0x00, 0x4d, 0x00, 0x42, 0x00, 0x47, 0x00, 0x40, 0x00,
    0xff, 0xff, 0x00, 0x00,
};

/* .data 0x022AB1E0-0x022AB9C0. Equal sizes: this order of definition gives the ROM's order. */
u16 data_022AB1F0[8] = {166, 167, 161, 168, 163, 165, 164, 162};    /* sprite id of each element */
u16 data_022AB1E0[8] = {28, 29, 30, 31, 32, 33, 34, 35};            /* sprite of each row: left 0-3, right 4-7 */
s16 data_022AB200[16] = {                                           /* x, y of each row */
    24, 64, 24, 80, 24, 96, 24, 112,
    144, 64, 144, 80, 144, 96, 144, 112
};
Area data_022AB220[6] = {
    {16, 48, 112, 64}, {16, 64, 112, 80}, {16, 80, 112, 96}, {16, 96, 112, 112},
    {8, 160, 48, 192}, {112, 160, 240, 192}
};
Area data_022AB250[6] = {
    {128, 48, 232, 64}, {128, 64, 232, 80}, {128, 80, 232, 96}, {128, 96, 232, 112},
    {8, 160, 48, 192}, {48, 160, 88, 192}
};
Area data_022AB2B8[7] = {
    {16, 48, 112, 64}, {16, 64, 112, 80}, {16, 80, 112, 96}, {16, 96, 112, 112}, {16, 112, 112, 128},
    {8, 160, 48, 192}, {112, 160, 240, 192}
};
Area data_022AB280[7] = {
    {16, 48, 112, 64}, {16, 64, 112, 80}, {16, 80, 112, 96}, {16, 96, 112, 112}, {16, 112, 112, 128},
    {8, 160, 48, 192}, {112, 160, 240, 192}
};
Area data_022AB2F0[8] = {
    {132, 48, 236, 64}, {132, 64, 236, 80}, {132, 80, 236, 96}, {132, 96, 236, 112}, {132, 112, 236, 128},
    {132, 128, 236, 144}, {8, 160, 48, 192}, {240, 30, 256, 160}
};
Area data_022AB330[9] = {
    {132, 48, 236, 64}, {132, 64, 236, 80}, {132, 80, 236, 96}, {132, 96, 236, 112}, {132, 112, 236, 128},
    {132, 128, 236, 144}, {8, 160, 48, 192}, {40, 160, 88, 192}, {240, 30, 256, 160}
};
Sprite data_022AB378[19] = {
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {367, 8, 192, 2, 0, 0, 1, 0},
    {607, 176, 160, 3, 0, 0, 1, 0},
    {348, 0, 0, 5, 0, 0, 1, 0},
    {249, 16, 48, 4, 0, 0, 1, 0},
    {249, 16, 64, 4, 0, 0, 1, 0},
    {249, 16, 80, 4, 0, 0, 1, 0},
    {249, 16, 96, 4, 0, 0, 1, 0},
    {249, 16, 112, 4, 0, 0, 1, 0},
    {249, 136, 48, 4, 0, 0, 1, 0},
    {249, 136, 64, 4, 0, 0, 1, 0},
    {249, 136, 80, 4, 0, 0, 1, 0},
    {249, 136, 96, 4, 0, 0, 1, 0},
    {249, 136, 112, 4, 0, 0, 1, 0},
    {249, 136, 128, 4, 0, 0, 1, 0},
    {608, 240, 32, 6, 0, 0, 1, 0},
};
Sprite data_022AB4A8[38] = {
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {351, 999, 999, 0, 0, 0, 1, 0},
    {367, 8, 192, 2, 0, 0, 1, 0},
    {607, 176, 160, 3, 0, 0, 1, 0},
    {366, 48, 192, 2, 0, 0, 1, 0},
    {166, 16, 160, 0, 0, 0, 0, 1},
    {167, 16, 160, 0, 0, 0, 0, 1},
    {161, 16, 160, 0, 0, 0, 0, 1},
    {168, 16, 160, 0, 0, 0, 0, 1},
    {163, 16, 160, 0, 0, 0, 0, 1},
    {165, 16, 160, 0, 0, 0, 0, 1},
    {164, 16, 160, 0, 0, 0, 0, 1},
    {162, 16, 160, 0, 0, 0, 0, 1},
    {166, 136, 160, 0, 0, 0, 0, 1},
    {167, 136, 160, 0, 0, 0, 0, 1},
    {161, 136, 160, 0, 0, 0, 0, 1},
    {168, 136, 160, 0, 0, 0, 0, 1},
    {163, 136, 160, 0, 0, 0, 0, 1},
    {165, 136, 160, 0, 0, 0, 0, 1},
    {164, 136, 160, 0, 0, 0, 0, 1},
    {162, 136, 160, 0, 0, 0, 0, 1},
    {512, 16, 40, 1, 0, 0, 0, 1},
    {512, 136, 40, 1, 0, 0, 0, 1},
    {512, 16, 48, 4, 0, 0, 1, 0},
    {512, 16, 64, 4, 0, 0, 1, 0},
    {512, 16, 80, 4, 0, 0, 1, 0},
    {512, 16, 96, 4, 0, 0, 1, 0},
    {512, 16, 112, 4, 0, 0, 1, 0},
    {512, 136, 48, 4, 0, 0, 1, 0},
    {512, 136, 64, 4, 0, 0, 1, 0},
    {512, 136, 80, 4, 0, 0, 1, 0},
    {512, 136, 96, 4, 0, 0, 1, 0},
    {512, 136, 112, 4, 0, 0, 1, 0},
    {512, 136, 128, 4, 0, 0, 1, 0},
    {348, 0, 0, 5, 0, 0, 1, 0},
    {608, 240, 32, 6, 0, 0, 1, 0},
};
Sprite data_022AB708[42] = {
    {395, 16, 80, 1, 0, 0, 0, 1},
    {395, 136, 80, 1, 0, 0, 0, 1},
    {396, 80, 80, 1, 0, 0, 0, 1},
    {396, 200, 80, 1, 0, 0, 0, 1},
    {397, 16, 96, 1, 0, 0, 0, 1},
    {397, 136, 96, 1, 0, 0, 0, 1},
    {145, 80, 96, 1, 0, 0, 0, 1},
    {145, 200, 96, 1, 0, 0, 0, 1},
    {166, 112, 96, 2, 0, 0, 0, 1},
    {167, 112, 96, 2, 0, 0, 0, 1},
    {161, 112, 96, 2, 0, 0, 0, 1},
    {168, 112, 96, 2, 0, 0, 0, 1},
    {163, 112, 96, 2, 0, 0, 0, 1},
    {165, 112, 96, 2, 0, 0, 0, 1},
    {164, 112, 96, 2, 0, 0, 0, 1},
    {162, 112, 96, 2, 0, 0, 0, 1},
    {166, 232, 96, 3, 0, 0, 0, 1},
    {167, 232, 96, 3, 0, 0, 0, 1},
    {161, 232, 96, 3, 0, 0, 0, 1},
    {168, 232, 96, 3, 0, 0, 0, 1},
    {163, 232, 96, 3, 0, 0, 0, 1},
    {165, 232, 96, 3, 0, 0, 0, 1},
    {164, 232, 96, 3, 0, 0, 0, 1},
    {162, 232, 96, 3, 0, 0, 0, 1},
    {498, 48, 64, 4, 0, 0, 0, 1},
    {498, 168, 64, 5, 0, 0, 0, 1},
    {367, 8, 192, 2, 0, 0, 1, 0},
    {607, 176, 160, 3, 0, 0, 1, 0},
    {166, 24, 64, 4, 0, 0, 1, 0},
    {166, 24, 80, 4, 0, 0, 1, 0},
    {166, 24, 96, 4, 0, 0, 1, 0},
    {166, 24, 112, 4, 0, 0, 1, 0},
    {166, 144, 64, 4, 0, 0, 1, 0},
    {166, 144, 80, 4, 0, 0, 1, 0},
    {166, 144, 96, 4, 0, 0, 1, 0},
    {166, 144, 112, 4, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {351, 16, 56, 5, 0, 0, 1, 0},
    {608, 240, 32, 6, 0, 0, 1, 0},
    {366, 48, 192, 2, 0, 0, 1, 0},
};

/* .bss 0x022AB9C0-0x022AC2F8 */
Walker data_022AB9C0;
ItemSlot data_022AB9CC[5];  /* left list */
Entry data_022ABA08[5];     /* left list of the third screen */
Entry data_022ABA6C[50];    /* right list of the third screen */
ItemSlot data_022ABE54[99]; /* right list */

/* ---- the moves of a Digimon ---- */
/* 0x022A4CA0 */
void func_ov13_022A4CA0(Work *p, Mon *mon)
{
    s32 i;
    u8 ui;
    u8 cu;

    p->mon = mon;
    p->phase = 0;
    p->knownCount = 0;
    p->done = 0;
    p->opened = 0;

    ui = 0;
    do {
        p->stock[ui] = data_021F7C38[ui];
        ui++;
    } while (ui < 4);

    for (cu = p->rightCount = 0; cu < 4; cu++) {
        if (p->mon->moves[cu] != 0xffff) {
            p->rightCount = p->rightCount + 1;
        }
    }

    for (cu = p->leftCount = 0; cu < 4; cu++) {
        if (p->stock[cu] != 0xffff) {
            p->leftCount = p->leftCount + 1;
        }
    }

    ui = 0;
    do {
        data_022AB1E0[ui] = (u16)(ui + 0x1c);
        ui++;
    } while (ui < 8);

    sub_0202eb88(0xd);
    {
        u16 *reg = (u16 *)REG_POWCNT_ADDR;
        u16 v = *reg;
        v &= ~0x8000;
        *reg = v;
    }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);

    i = 0;
    do {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
        i++;
    } while (i < 4);

    sub_0207f158(p->topPal, 0x59, 3, 0xd);
    sub_0207f194(p->subPal, 0x59, 3, 0xd);
    p->topBg = sub_0204d1b0(0xd2, 0xe, 6, 1, 0x2710);
    p->subBg = sub_0204d180(0xd2, 0xe, 6, 1, 0x2710);
    p->topFont = sub_0204ef08(2, -1, 0xe);
    p->subFont = sub_0204edbc(2, -1, 0xe);
    sub_0204e848(0, 1);
    sub_0204e82c(1, 2);

    ui = 0;
    do {
        if (p->stock[ui] != 0xffff) {
            u8 *m = sub_02032e4c(p->stock[ui]);
            data_022AB708[(u16)(ui + 0x1c)].id = data_022AB1F0[m[4]];
        }
        if (p->mon->moves[ui] != 0xffff) {
            u8 *m = sub_02032e4c(p->mon->moves[ui]);
            data_022AB708[(u16)(ui + 0x20)].id = data_022AB1F0[m[4]];
        }
        ui++;
    } while (ui < 4);

    sub_020cc4c8(data_022AB708, 0x2a);
}

/* 0x022A4F5C */
void func_ov13_022A4F5C(Work *p)
{
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0(p->subFont);
    sub_0204f2bc(p->topFont);
    sub_0204d430(p->subBg);
    sub_0204d444(p->topBg);
    sub_0207f990(p->subPal);
    sub_0207f990(p->topPal);
    sub_020823d8(sub_0208245c());
}

/* 0x022A4FAC */
void func_ov13_022A4FAC(Work *p)
{
    u32 i;
    s32 n, v;
    u16 *a, *b, *c;

    switch (p->phase) {
    case 0:
        n = 0;
        p->knownCount = 0;
        for (i = 0; i < 7; i++) {
            if (p->mon->moves[i] != 0xffff) {
                p->knownCount++;
                p->known[n] = p->mon->moves[i];
                n++;
            }
        }
        if (p->knownCount > 4) {
            p->done++;
            p->phase = 2;
            break;
        }
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        func_ov13_022A570C(p);
        func_ov13_022A5414(p);
        p->phase = 1;
        break;

    case 1:
        if (sub_0204cf44() == 0) {
            p->phase = 4;
        }
        break;

    case 4:
        a = sub_0203d714(data_022AA55C, 0xb);
        b = sub_0203d714(data_022AA55C, 0x19);
        c = sub_0203d714(data_022AA55C, 0x1a);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->phase = 5;
        break;

    case 5:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        if (v == 0) {
            p->phase = 8;
        } else {
            p->phase = 6;
        }
        break;

    case 6:
        a = sub_0203d714(data_022AA55C, 0xc);
        b = sub_0203d714(data_022AA55C, 0x1b);
        c = sub_0203d714(data_022AA55C, 0x1c);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->phase = 7;
        break;

    case 7:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        if (v == 0) {
            p->phase = 0xc;
        } else {
            p->phase = 4;
        }
        break;

    case 8:
        sub_020cc7e0(0x1a, 1);
        sub_020cc7e0(0x1b, 1);
        sub_020cc7b4(0x1b, 0);
        func_ov13_022A5808(p, p->stock[0], 0);
        func_ov13_022A590C(p, 0);
        sub_020cc7e0(0x24, 1);
        sub_020cc7e0(0x25, 1);
        sub_020cc7b4(0x24, 0);
        sub_020cc7b4(0x25, 2);
        p->left = 0;
        p->right = 0;
        p->state = 0;
        p->phase = 9;
        func_ov13_022A5A24(p, 0);
        /* fall through */
    case 9:
        if (func_ov13_022A662C(p) == 0) {
            break;
        }
        p->phase = 0xa;
        func_ov13_022A5EA4(p);
        break;

    case 10:
        a = sub_0203d714(data_022AA55C, 0xd);
        b = sub_0203d714(data_022AA55C, 0x17);
        c = sub_0203d714(data_022AA55C, 0x18);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->phase = 0xb;
        break;

    case 11:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        if (v == 0) {
            p->phase = 0xc;
        } else {
            p->phase = 8;
        }
        break;

    case 12:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        p->phase = 0xd;
        break;

    case 13:
        if (sub_0204cf44() != 0) {
            break;
        }
        func_ov13_022A5D94(p, 0);
        func_ov13_022A5C1C(p, 0);
        func_ov13_022A5BC0(p);
        sub_020cc7e0(0x1a, 0);
        sub_020cc7e0(0x1b, 0);
        sub_020cc7e0(0x24, 0);
        sub_020cc7e0(0x25, 0);
        sub_020cc7e0(0x26, 0);
        sub_020cc7e0(0x27, 0);
        p->done++;
        p->phase = 2;
        func_ov13_022A5420(p);
        break;

    default:
        break;
    }

    sub_020cc61c();
    func_ov13_022A542C(p);
}

/* 0x022A5414 */
void func_ov13_022A5414(Work *p)
{
    p->walk = 0;
}

/* 0x022A5420 */
void func_ov13_022A5420(Work *p)
{
    p->walk = 100;
}

/* 0x022A542C: the Digimon walks through the picture */
void func_ov13_022A542C(Work *p)
{
    u16 st;
    u8 *r5;
    u16 t;

    st = p->walk;
    switch (st) {
    case 0:
        sub_020603f0();
        t = (u16)sub_02030698(p->mon->kind);
        data_022AB9C0.id = sub_02060a74(t, -32, 0xb4, 0);
        r5 = sub_02062370(data_022AB9C0.id);
        *(u16 *)(r5 + 0x84) = 0;
        sub_02061a00(data_022AB9C0.id, 0x70);
        sub_02066c44(data_022AB9C0.id);
        sub_02062b9c(r5, 0xa);
        data_022AB9C0.x = -32;
        p->walk += 1;
        break;
    case 1:
        if (data_022AB9C0.x <= 0x80) {
            data_022AB9C0.x += 2;
            r5 = sub_02062370(data_022AB9C0.id);
            *(u16 *)(r5 + 2) = (u16)data_022AB9C0.x;
        } else {
            sub_02062b9c(sub_02062370(data_022AB9C0.id), 0xf);
            p->walk += 1;
            data_022AB9C0.timer = 0;
        }
        break;
    case 2:
        data_022AB9C0.timer += 1;
        if (data_022AB9C0.timer > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.id), 0xd);
            p->walk += 1;
            data_022AB9C0.timer = 0;
        }
        break;
    case 3:
        data_022AB9C0.timer += 1;
        if (data_022AB9C0.timer > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.id), 8);
            p->walk += 1;
            data_022AB9C0.timer = 0;
        }
        break;
    case 4:
        data_022AB9C0.timer += 1;
        if (data_022AB9C0.timer > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.id), 8);
            p->walk += 1;
            data_022AB9C0.timer = 0;
        }
        break;
    case 5:
        data_022AB9C0.timer += 1;
        if (data_022AB9C0.timer > 6) {
            sub_02062b9c(sub_02062370(data_022AB9C0.id), 0x11);
            p->walk += 1;
            data_022AB9C0.timer = 0;
        }
        break;
    case 6:
        data_022AB9C0.timer += 1;
        if (data_022AB9C0.timer > 0x50) {
            sub_02062b9c(sub_02062370(data_022AB9C0.id), 0xa);
            p->walk += 1;
        }
        break;
    case 7:
        if (data_022AB9C0.x <= 0x110) {
            data_022AB9C0.x += 2;
            r5 = sub_02062370(data_022AB9C0.id);
            *(u16 *)(r5 + 2) = (u16)data_022AB9C0.x;
        } else {
            data_022AB9C0.x = -32;
            p->walk = 1;
        }
        break;
    case 100:
        sub_02061d5c(data_022AB9C0.id);
        sub_02060524();
        p->walk += 1;
        break;
    default:
        break;
    }
}

/* 0x022A570C: the window with the Digimon's name */
void func_ov13_022A570C(Work *p)
{
    WindowParam s;
    if (!(p->opened & 0x20)) {
        p->opened = p->opened | 0x20;
        p->font[5] = sub_0204e95c(0x97, -1, 6);
        s.kind = 1;
        s.x = 1;
        s.y = 1;
        s.font = p->font[5];
        s.cx = 0xe;
        s.cy = 0x2d;
        s.w = 0x12;
        s.h = 2;
        s.unk20 = s.unk22 = 0;
        s.unk24 = 0x14;
        s.unk26 = 0;
        s.unk28 = 0xffff;
        s.unk2c = 0;
        p->win[5] = sub_0204f510(&s);
        sub_0204fe74(p->win[5], -1, -1, -1, -1, 0xffff);
        sub_02051724(p->win[5], 1, 0, 9, 2, p->mon->name, 0, 2, 0x80);
    }
}

/* 0x022A5808 */
void func_ov13_022A5808(Work *p, u16 id, s32 right)
{
    WindowParam s;
    s8 *font;
    s32 idx;
    s32 t;
    u16 fl = p->opened;
    if (right == 0) {
        if (fl & 1) {
            return;
        }
        fl = fl | 1;
        idx = 0;
        t = 0;
        p->opened = fl;
    } else {
        if (fl & 2) {
            return;
        }
        fl = fl | 2;
        p->opened = fl;
        idx = 1;
        t = 0;
    }
    font = p->font;
    font[idx] = sub_0204e95c(0x66, -1, (s8)t);
    s.kind = 1;
    s.x = (s16)(right * 0xf + 1);
    s.y = 4;
    s.font = font[idx];
    s.cx = 0;
    s.cy = 0;
    s.w = 0xf;
    s.h = 0x10;
    s.unk20 = s.unk22 = 0;
    s.unk24 = 0xf0;
    s.unk26 = 0;
    s.unk28 = 0xffff;
    s.unk2c = 0;
    p->win[idx] = sub_0204f510(&s);
    func_ov13_022A5F00(p, id, right);
}

/* 0x022A590C */
void func_ov13_022A590C(Work *p, s32 right)
{
    WindowParam s;
    s8 *font;
    s32 idx;
    s32 t;
    u16 fl = p->opened;
    if (right == 0) {
        if (fl & 4) {
            return;
        }
        fl = fl | 4;
        p->opened = fl;
        idx = 2;
        t = 0;
    } else {
        if (fl & 8) {
            return;
        }
        fl = fl | 8;
        p->opened = fl;
        idx = 3;
        t = 0;
    }
    font = p->font;
    font[idx] = sub_0204e8d4(0x68, -1, (s8)t);
    s.kind = 0;
    s.x = (s16)(right * 0xf + 1);
    s.y = 5;
    s.font = font[idx];
    s.cx = (s16)(right * 0xf + 1);
    s.cy = 5;
    s.w = 0xe;
    s.h = 0xa;
    s.unk22 = 0;
    s.unk20 = 0;
    if (right == 0) {
        s.unk24 = 0xffff;
        s.unk26 = 0x118;
    } else {
        s.unk24 = 0xf0;
        s.unk26 = 0;
    }
    s.unk28 = 0xffff;
    s.unk2c = 0;
    p->win[idx] = sub_0204f510(&s);
    func_ov13_022A6284(p, right);
}

/* 0x022A5A24: the message line. Original bug kept (bugs.md): msg has no initialiser, so a mode outside 0..5 passes the
   caller's r5 to 02051724. */
void func_ov13_022A5A24(Work *p, s32 mode)
{
    WindowParam s;
    s32 win = 4;
    s32 x;
    u16 *msg;
    s32 t;
    if (!(p->opened & 0x10)) {
        p->opened |= 0x10;
        t = 0;
        p->font[win] = sub_0204e8d4(0x68, -1, (s8)t);    /* conversion kept: the ROM shows only a 0 here, but extends to s8 in the six similar calls of this file */
        s.kind = 0;
        s.x = 0;
        s.y = 0;
        s.font = p->font[win];
        s.cx = 0;
        s.cy = 0;
        s.w = 0x20;
        s.h = 4;
        s.unk22 = 0;
        s.unk20 = 0;
        s.unk24 = 0x80;
        s.unk26 = 0;
        s.unk28 = 0xffff;
        s.unk2c = 0;
        p->win[win] = sub_0204f510(&s);
    }
    x = 0;
    if (mode == 0) {
        msg = sub_0203d714(data_022AA55C, 0x13);
    }
    if (mode == 1) {
        msg = sub_0203d714(data_022AA55C, 0x14);
    }
    if (mode == 2) {
        msg = sub_0203d714(data_022AA55C, 0x11);
    }
    if (mode == 3) {
        msg = sub_0203d714(data_022AA55C, 0x12);
    }
    if (mode == 4) {
        msg = sub_0203d714(data_022AA55C, 0x23);
    }
    if (mode == 5) {
        msg = sub_0203d714(data_022AA55C, 0x24);
    }
    sub_0204fe74(p->win[win], -1, -1, -1, -1, 0xffff);
    sub_02051724(p->win[win], 2, 1, 0x20, 2, msg, (u16)(x * 2), 2, 0x80);
}

/* 0x022A5BC0 */
void func_ov13_022A5BC0(Work *p)
{
    u16 *f = &p->opened;
    if (*f & 0x20) {
        *f &= ~0x20;
        sub_0204fe74(p->win[5], -1, -1, -1, -1, 0xffff);
        sub_0204f384(p->font[5]);
        sub_0204f99c(p->win[5]);
    }
}

/* 0x022A5C1C */
void func_ov13_022A5C1C(Work *p, s32 right)
{
    u16 *f = &p->opened;
    u32 i;
    s32 idx;
    if (right == 0) {
        if (!(*f & 1)) {
            return;
        }
        idx = 0;
        *f &= ~1;
        sub_0204fe74(p->win[0], -1, -1, -1, -1, 0xffff);
        sub_020cc7e0(0, 0);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(4, 0);
        sub_020cc7e0(6, 0);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 8), 0);
            i++;
        } while (i < 8);
        sub_020cc7e0(0x18, 0);
    } else {
        if (!(*f & 2)) {
            return;
        }
        idx = 1;
        *f &= ~2;
        sub_0204fe74(p->win[1], -1, -1, -1, -1, 0xffff);
        sub_020cc7e0(1, 0);
        sub_020cc7e0(3, 0);
        sub_020cc7e0(5, 0);
        sub_020cc7e0(7, 0);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 0x10), 0);
            i++;
        } while (i < 8);
        sub_020cc7e0(0x19, 0);
    }
    sub_0204f384(p->font[idx]);
    sub_0204f99c(p->win[idx]);
}

/* 0x022A5D94 */
void func_ov13_022A5D94(Work *p, s32 right)
{
    u16 *f = &p->opened;
    u32 i;
    s32 idx;
    if (right == 0) {
        if (!(*f & 4)) {
            return;
        }
        idx = 2;
        *f &= ~4;
        sub_0204fe74(p->win[2], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0(data_022AB1E0[i], 0);
            i++;
        } while (i < 4);
    } else {
        if (!(*f & 8)) {
            return;
        }
        idx = 3;
        *f &= ~8;
        sub_0204fe74(p->win[3], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0(data_022AB1E0[i + 4], 0);
            i++;
        } while (i < 4);
        sub_020cc7e0(0x28, 0);
    }
    sub_0204f384(p->font[idx]);
    sub_0204f99c(p->win[idx]);
}

/* 0x022A5EA4 */
void func_ov13_022A5EA4(Work *p)
{
    u16 *f = &p->opened;
    if (*f & 0x10) {
        *f &= ~0x10;
        sub_0204fe74(p->win[4], -1, -1, -1, -1, 0xffff);
        sub_0204f384(p->font[4]);
        sub_0204f99c(p->win[4]);
    }
}

/* the description of a move */
void func_ov13_022A5F00(Work *p, u16 id, s32 right)
{
    u8 *m;
    u8 bits[8];
    u16 num[16];
    u32 k;
    s32 idx;
    u16 *str;
    u8 flag;

    m = sub_02032e4c(id);
    bits[0] = (u8)((*(u32 *)(m + 0x10) << 3) >> 31);
    bits[1] = (u8)((*(u32 *)(m + 0x10) << 4) >> 31);
    bits[2] = (u8)((*(u32 *)(m + 0x10) << 5) >> 31);
    bits[3] = (u8)((*(u32 *)(m + 0x10) << 6) >> 31);
    bits[4] = (u8)((*(u32 *)(m + 0x10) << 7) >> 31);
    flag = (u8)(*(u32 *)(m + 0x10) >> 31);

    if (right == 0) {
        if ((p->opened & 1) == 0) {
            return;
        }
        idx = 0;
        sub_020cc7e0(0, 1);
        sub_020cc7e0(2, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7e0(6, 1);
        for (k = 0; k < 8; k++) {
            sub_020cc7e0((u16)(k + 8), 0);
        }
        sub_020cc7e0((u16)(m[4] + 8), 1);
        sub_020cc7e0(0x18, 1);
        func_ov13_022A6468(flag, bits, 4);
    } else {
        if ((p->opened & 2) == 0) {
            return;
        }
        idx = 1;
        sub_020cc7e0(1, 1);
        sub_020cc7e0(3, 1);
        sub_020cc7e0(5, 1);
        sub_020cc7e0(7, 1);
        for (k = 0; k < 8; k++) {
            sub_020cc7e0((u16)(k + 0x10), 0);
        }
        sub_020cc7e0((u16)(m[4] + 0x10), 1);
        sub_020cc7e0(0x19, 1);
        func_ov13_022A6468(flag, bits, 5);
    }

    sub_0204fe74(p->win[idx], -1, -1, -1, -1, 0xffff);
    str = sub_0203d77c((s16)id);
    sub_02051724(p->win[idx], 1, 1, 9, 2, str, 0, 2, 0x80);
    sub_0203d86c(*(s16 *)(m + 2), 3, num, 0);
    sub_02051724(p->win[idx], 0xb, 4, 3, 2, num, 0x14, 2, 0x80);
    str = sub_0203d794((s16)id);
    sub_02051724(p->win[idx], 1, 8, 0xd, 6, str, 0x1a, 2, 0x80);

    if ((u8)(m[6] + 0xff) <= 2) {
        sub_0203d86c(*(s16 *)(m + 8), 3, num, 0);
        sub_02051724(p->win[idx], 6, 6, 3, 2, num, 0x68, 2, 0x80);
    } else {
        u16 none[4] = {0x18, 0x18, 0x18, 0xffff}; /* "???" */

        sub_02051724(p->win[idx], 6, 6, 3, 2, none, 0x68, 2, 0x80);
    }
}

/* the move's names in the window */
void func_ov13_022A6284(Work *p, s32 right)
{
    u16 i;
    u16 id;
    s32 tile;

    if (right == 0) {
        sub_0204fe74(p->win[2], -1, -1, -1, -1, 0xffff);
        for (i = 0; i < 4; i++) {
            id = p->stock[i];
            if (id != 0xFFFF) {
                /* the text is looked up before the row position is computed (fn+0x6c, 0x78 and 0x140, 0x160) */
                u16 *str = sub_0203d77c(id);

                sub_02051a04(p->win[2], 3, (s16)(i * 2 + 1), 9, 2, str, (u16)(((i * 2 + 1) * 0xe + 3) * 2), 0, 0xc, 2, 0);
                sub_020cc7e0(data_022AB1E0[i], 1);
            } else {
                sub_020cc7e0(data_022AB1E0[i], 0);
            }
        }
        return;
    }
    sub_0204fe74(p->win[3], -1, -1, -1, -1, 0xffff);
    for (i = 0, tile = 0; i < 4; i++) {
        id = p->mon->moves[i];
        if (id != 0xFFFF) {
            u16 *str = sub_0203d77c(id);

            sub_02051724(p->win[3], 3, (s16)(i * 2 + 1), 9, 2, str, (u16)tile, 2, 0x80);
            tile += 0x14;
            sub_020cc7e0(data_022AB1E0[i + 4], 1);
        } else {
            sub_020cc7e0(data_022AB1E0[i + 4], 0);
        }
    }
    sub_020cc7e0(0x28, 1);
    sub_020cc7b4(0x28, 0);
}

void func_ov13_022A6468(s32 on, u8 *bits, s16 row)
{
    u16 base = (u16)(row * 0x10 + 0x900);
    u32 i;
    if (on == 0) {
        i = 0;
        do {
            if (bits[i] != 0) {
                sub_0204ca6c(0x31F, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x31F + 0xE40, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1CE7, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x4E73, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            }
            i = (i + 1) & 0xffff;
        } while (i < 5);
    } else {
        i = 0;
        do {
            if (bits[i] != 0) {
                sub_0204ca6c(0x7F46, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x7D00, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1CE7, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x4E73, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            }
            i = (i + 1) & 0xffff;
        } while (i < 5);
    }
    sub_0204c214();
}

/* input of the moves screen; 1 = leave */
s32 func_ov13_022A662C(Work *menu)
{
    if (menu->state == 0) {
        s32 touch;
        u32 low;
        u8 key;

        sub_020cc7e0(0x29, 0);
        touch = sub_02055d70(data_022AB220, 6);
        key = 0xff;
        if ((touch >> 8) != 0xff) {
            key = touch >> 8;
            if (key <= (u8)(menu->leftCount - 1)) {
                menu->left = key;
                key = 4;
            }
            if (key == 5) {
                menu->left = menu->leftCount;
            }
        } else if ((low = touch & 0xff) != 0xff) {
            key = low;
            if (key < menu->leftCount) {
                if (menu->left != key) {
                    sub_0204bfa4(0);
                }
                menu->left = key;
                key = 0xfe;
            } else if (key == 5) {
                if (menu->left != menu->leftCount) {
                    sub_0204bfa4(0);
                }
                menu->left = menu->leftCount;
                key = 0xfe;
            } else if (key == 4) {
                key = 0xff;
            }
        } else if (sub_02080abc() & 1) {
            key = 4;
        } else if (sub_02080abc() & 2) {
            key = 5;
        }

        if (key == 4) {
            if (menu->left < menu->leftCount) {
                sub_020cc7b4(0x24, 1);
                sub_020cc7b4(0x25, 3);
                sub_020cc7e0(0x26, 1);
                sub_020cc7e0(0x27, 1);
                sub_020cc7b4(0x26, 0);
                sub_020cc7b4(0x27, 2);
                func_ov13_022A5A24(menu, 1);
                func_ov13_022A590C(menu, 1);
                func_ov13_022A5808(menu, menu->mon->moves[menu->right], 1);
                menu->state = 1;
                sub_020cc7e0(0x1b, 0);
                sub_020cc7e0(0x29, 1);
                sub_0204bfa4(1);
            } else if (menu->left == menu->leftCount) {
                sub_0204bfa4(1);
                return 1;
            }
        } else if (key == 5) {
            sub_0204bfa4(3);
            return 1;
        } else if (sub_02080aec() & 0x40) {
            if (menu->left == 0) {
                menu->left = menu->leftCount + 1;
            }
            menu->left--;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            menu->left++;
            if (menu->left == menu->leftCount + 1) {
                menu->left = 0;
            }
            sub_0204bfa4(0);
        }

        if ((sub_02080aec() & 0x40) || (sub_02080aec() & 0x80) || key == 0xfe) {
            if (menu->left != menu->leftCount) {
                func_ov13_022A5808(menu, menu->stock[menu->left], 0);
                sub_020cc7e0(0x24, 1);
                sub_020cc7e0(0x25, 1);
                sub_020cc7b4(0x1b, 0);
            } else {
                func_ov13_022A5C1C(menu, 0);
                sub_020cc7e0(0x24, 0);
                sub_020cc7e0(0x25, 0);
                sub_020cc7b4(0x1b, 1);
            }
            if (menu->left < menu->leftCount) {
                func_ov13_022A5F00(menu, menu->stock[menu->left], 0);
            }
        }
        sub_020cc81c(0x24, 0x10, menu->left * 16 + 0x30);
        sub_020cc81c(0x25, 0x70, menu->left * 16 + 0x30);
    } else if (menu->state == 1) {
        s32 touch;
        u32 low;
        u8 key;
        u8 row;

        touch = sub_02055d70(data_022AB250, 6);
        key = 0xff;
        if ((touch >> 8) != 0xff) {
            key = touch >> 8;
            if (key < menu->rightCount) {
                menu->right = key;
                key = 4;
            }
        } else if ((low = touch & 0xff) != 0xff) {
            row = low;
            if (row < menu->rightCount) {
                if (menu->right != row) {
                    sub_0204bfa4(0);
                }
                menu->right = row;
                key = 0xfe;
            }
        } else if (sub_02080abc() & 1) {
            key = 4;
        } else if (sub_02080abc() & 2) {
            key = 5;
        }

        if (key == 4) {
            func_ov13_022A5A24(menu, 0);
            menu->state = 2;
            sub_0204bfa4(1);
        } else if (key == 5) {
            sub_020cc7e0(0x26, 0);
            sub_020cc7e0(0x27, 0);
            sub_020cc7b4(0x24, 0);
            sub_020cc7b4(0x25, 2);
            sub_020cc7e0(0x1b, 1);
            menu->state = 0;
            menu->right = 0;
            func_ov13_022A5C1C(menu, 1);
            func_ov13_022A5D94(menu, 1);
            func_ov13_022A5F00(menu, menu->stock[menu->left], 0);
            sub_0204bfa4(3);
            return 0;
        } else if (sub_02080aec() & 0x40) {
            sub_0204bfa4(0);
            if (menu->right == 0) {
                menu->right = menu->rightCount;
            }
            menu->right--;
        } else if (sub_02080aec() & 0x80) {
            sub_0204bfa4(0);
            menu->right++;
            if (menu->right == menu->rightCount) {
                menu->right = 0;
            }
        }

        if ((sub_02080aec() & 0x40) || (sub_02080aec() & 0x80) || key == 0xfe) {
            func_ov13_022A5F00(menu, menu->mon->moves[menu->right], 1);
        }
        sub_020cc81c(0x26, 0x88, menu->right * 16 + 0x30);
        sub_020cc81c(0x27, 0xe8, menu->right * 16 + 0x30);
    } else if (menu->state == 2) {
        u16 tmp;
        u16 i;

        tmp = menu->mon->moves[menu->right];
        menu->mon->moves[menu->right] = menu->stock[menu->left];
        menu->stock[menu->left] = tmp;

        tmp = data_022AB1E0[menu->left];
        data_022AB1E0[menu->left] = data_022AB1E0[menu->right + 4];
        data_022AB1E0[menu->right + 4] = tmp;

        for (i = 0; i < 8; i++) {
            sub_020cc81c(data_022AB1E0[i], data_022AB200[i * 2], data_022AB200[i * 2 + 1]);
        }

        func_ov13_022A6284(menu, 0);
        func_ov13_022A6284(menu, 1);
        sub_020cc7e0(0x24, 1);
        sub_020cc7e0(0x25, 1);
        sub_020cc7e0(0x26, 0);
        sub_020cc7e0(0x27, 0);
        sub_020cc7b4(0x24, 0);
        sub_020cc7b4(0x25, 2);
        menu->state = 0;
        sub_020cc7e0(0x1b, 1);
        func_ov13_022A5F00(menu, menu->stock[menu->left], 0);
        func_ov13_022A5C1C(menu, 1);
        func_ov13_022A5D94(menu, 1);
    }
    return 0;
}

/* ---- the farm goods ---- */
void func_ov13_022A6D18(Work *p)
{
    s32 i;
    u16 *reg;
    p->phase = 0;
    p->done = 0;
    p->opened = 0;
    sub_0202eb88(0xd);
    reg = (u16 *)REG_POWCNT_ADDR;
    { u16 t = *reg; t &= ~0x8000; *reg = t; }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    i = 0;
    do {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
        i++;
    } while (i < 4);
    sub_0207f158(p->topPal, 0x59, 3, 0xd);
    sub_0207f194(p->subPal, 0x59, 3, 0xd);
    p->topBg = sub_0204d1b0(0xd2, 0xe, 6, 1, 0x2710);
    p->subBg = sub_0204d180(0xd2, 0xe, 6, 1, 0x2710);
    p->topFont = sub_0204ef08(2, -1, 0xe);
    p->subFont = sub_0204edbc(2, -1, 0xe);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8(data_022AB4A8, 0x26);
    p->top = 0;
    func_ov13_022A8544();
}

void func_ov13_022A6E78(Work *p)
{
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0(p->subFont);
    sub_0204f2bc(p->topFont);
    sub_0204d430(p->subBg);
    sub_0204d444(p->topBg);
    sub_0207f990(p->subPal);
    sub_0207f990(p->topPal);
    sub_020823d8(sub_0208245c());
}

void func_ov13_022A6EC8(Work *p)
{
    u16 *st = &p->phase;
    u32 k;
    switch (*st) {
    case 0:
        k = 0;
        do {
            p->ids[k] = data_021F7C38[k];
            k = (k + 1) & 0xff;
        } while (k < 5);
        func_ov13_022A7A7C(p);
        sub_020cc7e0(6, 0);
        sub_020cc7e0(4, 1);
        sub_020cc7e0(5, 1);
        func_ov13_022A7084(p, data_022AB9CC[0].kind, 0);
        func_ov13_022A718C(p, 0);
        func_ov13_022A5A24(p, 2);
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        *st = 1;
        break;
    case 1:
        if (sub_0204cf44() == 0) {
            *st = 3;
            p->top = 0;
            p->state = 0;
            sub_020cc7e0(0, 1);
            sub_020cc7e0(1, 1);
            sub_020cc7b4(0, 0);
            sub_020cc7b4(1, 2);
        }
        break;
    case 2:
        break;
    case 3:
        if (func_ov13_022A7B78(p) != 0) {
            *st = 6;
        }
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        *st = 7;
        break;
    case 7:
        if (sub_0204cf44() == 0) {
            func_ov13_022A72AC(p, 0);
            func_ov13_022A73C4(p, 0);
            p->done = p->done + 1;
            *st = 2;
        }
        break;
    }
    sub_020cc61c();
}

void func_ov13_022A7084(Work *p, s32 id, s32 right)
{
    WindowParam s;
    s8 *font;
    s32 idx;
    s32 t;
    u16 fl = p->opened;
    if (right == 0) {
        if (fl & 1) {
            return;
        }
        fl = fl | 1;
        idx = 0;
        t = 0;
        p->opened = fl;
    } else {
        if (fl & 2) {
            return;
        }
        fl = fl | 2;
        p->opened = fl;
        idx = 1;
        t = 0;
    }
    font = p->font;
    font[idx] = sub_0204e95c(0x66, -1, (s8)t);
    s.kind = 1;
    s.x = (s16)(right * 0xf + 1);
    s.y = 4;
    s.font = font[idx];
    s.cx = 0x10;
    s.cy = 0;
    s.w = 0xf;
    s.h = 0x11;
    s.unk20 = s.unk22 = 0;
    s.unk24 = 0x10a;
    s.unk26 = 0;
    s.unk28 = 0xffff;
    s.unk2c = 0;
    p->win[idx] = sub_0204f510(&s);
    func_ov13_022A74DC(p, id, right);
}

void func_ov13_022A718C(Work *p, s32 right)
{
    WindowParam s;
    s8 *font;
    s32 idx;
    s32 t;
    u16 fl = p->opened;
    if (right == 0) {
        if (fl & 4) {
            return;
        }
        fl = fl | 4;
        p->opened = fl;
        idx = 2;
        t = 0;
    } else {
        if (fl & 8) {
            return;
        }
        fl = fl | 8;
        p->opened = fl;
        idx = 3;
        t = 0;
    }
    font = p->font;
    font[idx] = sub_0204e8d4(0x68, -1, (s8)t);
    s.kind = 0;
    s.x = (s16)(right * 0xf + 1);
    s.y = 5;
    s.font = font[idx];
    s.cx = (s16)(right * 0xf + 1);
    s.cy = 0x12;
    s.w = right * 2 + 0xe;
    s.h = right * 2 + 0xc;
    s.unk20 = s.unk22 = 0;
    if (right == 0) {
        s.unk24 = 0xffff;
        s.unk26 = 0x150;
    } else {
        s.unk24 = 0x10a;
        s.unk26 = 0;
    }
    s.unk28 = 0xffff;
    s.unk2c = 0;
    p->win[idx] = sub_0204f510(&s);
    func_ov13_022A7778(p, right);
}

void func_ov13_022A72AC(Work *p, s32 right)
{
    u16 *f = &p->opened;
    u32 i;
    s32 idx;
    if (right == 0) {
        if (!(*f & 1)) {
            return;
        }
        idx = 0;
        *f &= ~1;
        sub_0204fe74(p->win[0], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 7), 0);
            i++;
        } while (i < 8);
        sub_020cc7e0(0x17, 0);
    } else {
        if (!(*f & 2)) {
            return;
        }
        idx = 1;
        *f &= ~2;
        sub_0204fe74(p->win[1], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 0xf), 0);
            i++;
        } while (i < 8);
        sub_020cc7e0(0x18, 0);
    }
    sub_0204f384(p->font[idx]);
    sub_0204f99c(p->win[idx]);
}

void func_ov13_022A73C4(Work *p, s32 right)
{
    u16 *f = &p->opened;
    u32 i;
    s32 idx;
    if (right == 0) {
        if (!(*f & 4)) {
            return;
        }
        idx = 2;
        *f &= ~4;
        sub_0204fe74(p->win[2], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 0x19), 0);
            i++;
        } while (i < 5);
    } else {
        if (!(*f & 8)) {
            return;
        }
        idx = 3;
        *f &= ~8;
        sub_0204fe74(p->win[3], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 0x1e), 0);
            i++;
        } while (i < 6);
        sub_020cc7e0(0x24, 0);
        sub_020cc7e0(0x25, 0);
    }
    sub_0204f384(p->font[idx]);
    sub_0204f99c(p->win[idx]);
}

/* the description of a farm good */
void func_ov13_022A74DC(Work *p, s32 id, s32 right)
{
    Str2 num[2];
    u16 str[7] = {0xb, 0x2b, 0x35, 0, 0, 0x1b, 0xffff};
    u8 *obj;
    s32 idx;
    u8 level;
    u32 i;
    u8 kind;
    u8 rank;
    u16 flags;
    s16 textId;
    u8 *win;
    u16 *r;

    obj = sub_02032ccc(id);
    level = obj[2];
    kind = obj[3];
    rank = (u8)func_ov13_022A7A2C(id);
    flags = p->opened;

    if (right == 0) {
        if ((flags & 1) == 0) {
            return;
        }
        idx = 0;
        for (i = 0; i < 8; i++) {
            sub_020cc7e0((u16)(i + 7), 0);
        }
        if (kind < 8) {
            sub_020cc7e0((u16)(kind + 7), 1);
        }
        sub_020cc7e0(0x17, 1);
        sub_020cc7b4(0x17, rank);
    } else {
        if ((flags & 2) == 0) {
            return;
        }
        idx = 1;
        for (i = 0; i < 8; i++) {
            sub_020cc7e0((u16)(i + 0xf), 0);
        }
        if (kind < 8) {
            sub_020cc7e0((u16)(kind + 0xf), 1);
        }
        sub_020cc7e0(0x18, 1);
        sub_020cc7b4(0x18, rank);
    }

    win = p->win;
    sub_0204fe74(win[idx], -1, -1, -1, -1, 0xffff);
    textId = (s16)id;
    r = sub_0203d528(textId);
    sub_02051724(win[idx], 3, 1, 0xa, 2, r, 0, 2, 0x80);
    r = sub_0203d5d0(textId);
    sub_02051724(win[idx], 1, 3, 0xd, 8, r, 0x14, 2, 0x80);
    r = sub_0203dc60(kind);
    sub_02051724(win[idx], 2, 0xe, 0xa, 2, r, 0x7c, 2, 0x80);
    sub_0203d86c(level, 2, num[0].ch, 0);
    __memcpy(&str[3], num, sizeof(Str2));
    sub_02051724(win[idx], 8, 0xe, 7, 2, str, 0x90, 2, 0x80);
}

/* the rows of the left or right list */
void func_ov13_022A7778(Work *p, s32 right)
{
    u16 i;
    s32 k;
    u8 *e;
    s32 j;
    u16 rank;
    s32 q;

    if (right == 0) {
        sub_0204fe74(p->win[2], -1, -1, -1, -1, 0xffff);
        for (i = 0; i < 5; i++) {
            j = 2 * i + 1;
            k = j * 0xe + 3;
            e = (u8 *)data_022AB9CC + i * 0xc;
            if (*(u16 *)(e + 4) != 0xffff) {
                if (*(u32 *)(e + 8) != 0) {
                    rank = 3;
                } else {
                    rank = func_ov13_022A7A2C(*(u16 *)(e + 4));
                }
                sub_02051a04(p->win[2], 3, (s16)j, 9, 2, sub_0203d528((s16)*(u16 *)(e + 4)), (u16)(k << 1), 0, 0xc, 2, 0);
                sub_020cc7e0((u16)(i + 0x19), 1);
                sub_020cc7b4((u16)(i + 0x19), rank);
            } else {
                sub_020cc7e0((u16)(i + 0x19), 0);
            }
        }
        return;
    }

    sub_0204fe74(p->win[3], -1, -1, -1, -1, 0xffff);
    k = 0;
    for (i = 0; i < 6; i++) {
        e = (u8 *)data_022ABE54 + (i + p->top) * 0xc;
        if (*(u16 *)(e + 4) != 0xffff) {
            if (*(u32 *)(e + 8) != 0) {
                rank = 3;
            } else {
                rank = func_ov13_022A7A2C(*(u16 *)(e + 4));
            }
            e = (u8 *)data_022ABE54 + (i + p->top) * 0xc;
            sub_02051724(p->win[3], 3, (s16)(2 * i + 1), 9, 2, sub_0203d528((s16)*(u16 *)(e + 4)), (u16)(k << 1), 2, 0x80);
            k += 0xa;
            sub_020cc7e0((u16)(i + 0x1e), 1);
            sub_020cc7b4((u16)(i + 0x1e), rank);
        } else {
            sub_020cc7e0((u16)(i + 0x1e), 0);
        }
    }

    if (p->topMax != 0) {
        sub_020cc7e0(0x24, 1);
        q = (s32)0x64 / (s32)p->topMax;
        sub_020cc81c(0x24, 0xf0, (s16)((u16)(q * p->top) + 0x28));
    }
    sub_020cc7e0(0x25, 1);
    sub_020cc7b4(0x25, 1);
}

u16 func_ov13_022A7A2C(u32 id)
{
    u16 r = 0xFFFF;
    if (id >= 0x8F && id < 0x121) {
        r = 0;
    }
    if (id >= 0xB1 && id < 0x121) {
        r = 1;
    }
    if (id >= 0xEB && id < 0x121) {
        r = 2;
    }
    return r;
}

void func_ov13_022A7A7C(Work *p)
{
    u8 n = 0;
    u8 i = 0;
    u8 k;
    u8 r;

    do {
        data_022AB9CC[i].kind = 0xffff;
        data_022AB9CC[i].id = 0;
        data_022AB9CC[i].owner = 0;
        if (p->ids[i] != 0xffff) {
            r = func_ov13_022A7A2C(p->ids[i]);
            if (r != 0xffff) {
                data_022AB9CC[n].kind = p->ids[i];
                data_022AB9CC[n].id = -2;
                data_022AB9CC[n].owner = 0;
                n++;
            }
        }
        i++;
    } while (i < 5);
    p->leftCount = n;
    k = 0;
    do {
        data_022ABE54[k] = g_021357C8.bag[k];
        k++;
    } while (k < 99);
    p->rightCount = 0x63 - sub_0205f034();
    p->topMax = p->rightCount - 6;
}

/* input of the farm goods screen; 1 = leave */
s32 func_ov13_022A7B78(Work *p)
{
    u8 hit;
    u32 rep;
    u32 trg;
    u8 row;
    u8 sel;
    u8 top;
    s32 v;
    s32 lim;
    u32 y;
    u16 dy;
    s32 i;
    u16 *a;
    u16 *b;
    u16 *c;
    ItemSlot ta;
    ItemSlot tb;

    rep = sub_02080aec();
    trg = sub_02080abc();
    row = p->left;
    sel = p->right;
    top = p->top;

    switch (p->state) {
    case 0:
        sub_020cc7e0(6, 0);
        sub_020cc7e0(5, 1);
        v = sub_02055d70(data_022AB280, 7);
        hit = 0xff;
        if ((v >> 8) != 0xff) {
            hit = v >> 8;
            if (hit < p->leftCount) {
                p->left = hit;
                hit = 5;
                sub_020cc7b4(5, 1);
            }
        } else if ((v & 0xff) != 0xff) {
            hit = v & 0xff;
            if (hit < p->leftCount) {
                p->left = hit;
                hit = 0xfe;
            }
            if (hit == 5) {
                hit = 0xff;
            }
            if (hit == 6) {
                hit = 0xff;
            }
        } else if (sub_02080abc() & 1) {
            hit = 5;
        } else if (sub_02080abc() & 2) {
            hit = 6;
        }

        if (hit == 5) {
            if (p->left < p->leftCount) {
                sub_020cc7b4(0, 1);
                sub_020cc7b4(1, 3);
                sub_020cc7e0(2, 1);
                sub_020cc7e0(3, 1);
                sub_020cc7b4(2, 0);
                sub_020cc7b4(3, 2);
                func_ov13_022A5A24(p, 3);
                func_ov13_022A7084(p, data_022ABE54[p->right + p->top].kind, 1);
                func_ov13_022A718C(p, 1);
                sub_020cc7e0(5, 0);
                sub_020cc7e0(6, 1);
                sub_0204bfa4(1);
                p->state = 1;
            } else if (p->left == p->leftCount) {
                p->state = 3;
                return 0;
            }
        } else if (hit == 6) {
            p->state = 3;
            return 0;
        } else if (rep & 0x40) {
            if (--p->left == 0xff) {
                if (trg & 0x40) {
                    p->left = p->leftCount;
                } else {
                    p->left = 0;
                }
            }
        } else if (rep & 0x80) {
            p->left++;
            if (p->left > p->leftCount) {
                if (trg & 0x80) {
                    p->left = 0;
                } else {
                    p->left = p->leftCount;
                }
            }
        }

        if (p->left != row || p->right != sel || p->top != top) {
            sub_0204bfa4(0);
            if (p->left < p->leftCount) {
                func_ov13_022A7084(p, data_022ABE54[p->right + p->top].kind, 0);
                func_ov13_022A74DC(p, data_022AB9CC[p->left].kind, 0);
            } else {
                func_ov13_022A72AC(p, 0);
            }
        }
        if (p->left < p->leftCount) {
            sub_020cc7e0(0, 1);
            sub_020cc7e0(1, 1);
            sub_020cc7b4(5, 0);
            sub_020cc81c(0, 0x10, p->left * 0x10 + 0x30);
            sub_020cc81c(1, 0x70, p->left * 0x10 + 0x30);
        } else {
            sub_020cc7e0(0, 0);
            sub_020cc7e0(1, 0);
            sub_020cc7b4(5, 1);
        }
        break;

    case 1:
        v = sub_02055d70(data_022AB330, 9);
        hit = 0xff;
        lim = p->rightCount > 6 ? 6 : p->rightCount;
        if ((v >> 8) != 0xff) {
            hit = v >> 8;
            if (hit < lim) {
                p->right = hit;
                hit = 6;
            }
        } else if ((v & 0xff) != 0xff) {
            hit = v & 0xff;
            if (hit < lim) {
                if (p->right != hit) {
                    sub_0204bfa4(0);
                }
                p->right = hit;
                hit = 0xfe;
            }
            if (hit == 8 && p->topMax != 0) {
                y = sub_0208119c();
                if (y >= 0x30 && y <= 0x94) {
                    dy = y - 0x30;
                    p->top = dy / (100 / (p->topMax + 1));
                    if (p->top > p->topMax) {
                        p->top = p->topMax;
                    }
                }
                hit = 0xfe;
            }
            if (hit == 6) {
                hit = 0;
            }
            if (hit == 7) {
                hit = 0;
            }
        } else if (sub_02080abc() & 1) {
            hit = 6;
        } else if (sub_02080abc() & 2) {
            hit = 7;
        }

        if (hit == 6) {
            p->state = 2;
            sub_0204bfa4(1);
        } else if (hit == 7) {
            sub_020cc7e0(2, 0);
            sub_020cc7e0(3, 0);
            sub_020cc7b4(0, 0);
            sub_020cc7b4(1, 2);
            p->state = 0;
            func_ov13_022A72AC(p, 1);
            func_ov13_022A73C4(p, 1);
            func_ov13_022A74DC(p, data_022AB9CC[p->left].kind, 0);
            func_ov13_022A5A24(p, 2);
            sub_0204bfa4(3);
            return 0;
        } else if ((rep & 0x40) && hit == 0xff) {
            sub_0204bfa4(0);
            if (p->right == 0) {
                if (p->top == 0) {
                    if (trg & 0x40) {
                        p->right = 5;
                        p->top = p->topMax;
                    }
                } else {
                    p->top--;
                    p->right = 0;
                }
            } else {
                p->right--;
            }
        } else if ((rep & 0x80) && hit == 0xff) {
            sub_0204bfa4(0);
            if (p->right >= 5) {
                if (p->top >= p->topMax) {
                    if (trg & 0x80) {
                        p->right = 0;
                        p->top = 0;
                    }
                } else {
                    p->right = 5;
                    p->top++;
                }
            } else {
                p->right++;
            }
        } else if ((rep & 0x20) && hit == 0xff) {
            if (p->top != 0 || p->right != 0) {
                sub_0204bfa4(0);
            }
            if (p->top > 6) {
                p->top -= 6;
            } else {
                p->top = 0;
                p->right = 0;
            }
        } else if ((rep & 0x10) && hit == 0xff) {
            if (p->top != p->topMax || p->right != 5) {
                sub_0204bfa4(0);
            }
            if (p->top <= p->topMax - 6) {
                p->top += 6;
            } else {
                p->top = p->topMax;
                p->right = 5;
            }
        }

        if ((rep & 0x40) || (rep & 0x80) || (rep & 0x20) || (rep & 0x10) || hit == 0xfe) {
            func_ov13_022A74DC(p, data_022ABE54[p->right + p->top].kind, 1);
            func_ov13_022A7778(p, 1);
        }
        sub_020cc81c(2, 0x88, p->right * 0x10 + 0x30);
        sub_020cc81c(3, 0xe8, p->right * 0x10 + 0x30);
        break;

    case 2:
        ta = data_022AB9CC[row];
        tb = data_022ABE54[p->right + p->top];
        data_022AB9CC[p->left] = tb;
        data_022ABE54[p->right + p->top] = ta;
        func_ov13_022A72AC(p, 1);
        func_ov13_022A73C4(p, 1);
        func_ov13_022A7778(p, 0);
        func_ov13_022A74DC(p, data_022AB9CC[p->left].kind, 0);
        func_ov13_022A5A24(p, 2);
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(3, 0);
        sub_020cc7b4(0, 0);
        sub_020cc7b4(1, 2);
        p->state = 0;
        break;

    case 3:
        func_ov13_022A5EA4(p);
        sub_020cc7b4(5, 1);
        sub_020cc7e0(0, 0);
        sub_020cc7e0(1, 0);
        a = sub_0203d714(data_022AA55C, 0x10);
        b = sub_0203d714(data_022AA55C, 0x17);
        c = sub_0203d714(data_022AA55C, 0x18);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->state = 4;
        break;

    case 4:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        switch (v) {
        case 0:
            for (i = 0; i < 5; i++) {
                sub_0205f0fc(data_022AB9CC[i].id);
            }
            for (i = 0; i < 0x63; i++) {
                if (data_022ABE54[i].id == -2) {
                    sub_0205f0ac(data_022ABE54[i].kind);
                }
            }
            return 1;
        case 1:
            p->state = 0;
            func_ov13_022A5A24(p, 2);
            break;
        }
        break;
    }
    return 0;
}

/* sorts the goods in the save block by id */
void func_ov13_022A8544(void)
{
    u32 i;
    u32 j;

    for (i = 0; i < 98; i++) {
        for (j = 98; j > i; j--) {
            if (g_021357C8.bag[j - 1].kind > g_021357C8.bag[j].kind) {
                ItemSlot t = g_021357C8.bag[j];
                g_021357C8.bag[j] = g_021357C8.bag[j - 1];
                g_021357C8.bag[j - 1] = t;
            }
        }
    }
}

/* ---- the third screen ---- */
void func_ov13_022A85D0(Work *p)
{
    s32 i;
    u8 j;
    u8 cnt;
    u16 *reg;

    p->phase = 0;
    p->state = 0;
    p->done = 0;
    p->opened = 0;
    sub_0202eb88(0xd);
    reg = (u16 *)REG_POWCNT_ADDR;
    {
        u16 t = *reg;
        t &= ~0x8000;
        *reg = t;
    }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    i = 0;
    do {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
        i++;
    } while (i < 4);
    sub_0207f158(p->topPal, 0x59, 3, 0xd);
    sub_0207f194(p->subPal, 0x59, 3, 0xd);
    p->topBg = sub_0204d1b0(0xd2, 0xe, 6, 1, 0x2710);
    p->subBg = sub_0204d180(0xd2, 0xe, 6, 1, 0x2710);
    p->topFont = sub_0204ef08(2, -1, 0xe);
    p->subFont = sub_0204edbc(2, -1, 0xe);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8(data_022AB378, 0x13);

    p->top = 0;
    for (j = 0; j < 5; j++) {
        if (data_021F7C38[j] != 0xffff) {
            data_022ABA08[j].uid = sub_0202e9d0();
        } else {
            data_022ABA08[j].uid = 0;
        }
        data_022ABA08[j].id = data_021F7C38[j];
    }
    __memcpy(data_022ABA6C, g_021357C8.items, sizeof(data_022ABA6C));

    cnt = 0;
    for (j = 0; j < 5; j++) {
        if (data_022ABA08[j].uid != 0) {
            cnt++;
        }
    }
    p->leftCount = cnt;

    cnt = 0;
    for (j = 0; j < 50; j++) {
        if (data_022ABA6C[j].uid != 0) {
            cnt++;
        }
    }
    p->rightCount = cnt;
    p->topMax = p->rightCount > 6 ? p->rightCount - 6 : 0;
}

void func_ov13_022A8848(Work *p)
{
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0(p->subFont);
    sub_0204f2bc(p->topFont);
    sub_0204d430(p->subBg);
    sub_0204d444(p->topBg);
    sub_0207f990(p->subPal);
    sub_0207f990(p->topPal);
    sub_020823d8(sub_0208245c());
}

void func_ov13_022A8898(Work *p)
{
    switch (p->phase) {
    case 0:
        sub_020cc7e0(4, 1);
        sub_020cc7e0(5, 1);
        sub_020cc7e0(0, 1);
        sub_020cc7b4(0, 0);
        sub_020cc7e0(1, 1);
        sub_020cc7b4(1, 2);
        func_ov13_022A8A1C(p, data_022ABA08[p->left].id, 0);
        func_ov13_022A8B24(p, 0);
        p->phase = 2;
        break;
    case 1:
        break;
    case 2:
        p->phase = 3;
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        break;
    case 3:
        if (sub_0204cf44() == 0) {
            p->phase = 4;
        }
        break;
    case 4:
        if (func_ov13_022A94B4(p) != 0) {
            p->phase = 5;
            func_ov13_022A5EA4(p);
        }
        break;
    case 5:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        p->phase = 6;
        break;
    case 6:
        if (sub_0204cf44() == 0) {
            func_ov13_022A9334(p, 0);
            func_ov13_022A93C0(p, 0);
            p->done = p->done + 1;
            p->phase = 2;
        }
        break;
    }
    sub_020cc61c();
}

void func_ov13_022A8A1C(Work *p, s32 id, s32 right)
{
    WindowParam s;
    s8 *font;
    s32 idx;
    s32 t;
    u16 fl = p->opened;
    if (right == 0) {
        if (fl & 1) {
            return;
        }
        fl = fl | 1;
        idx = 0;
        t = 0;
        p->opened = fl;
    } else {
        if (fl & 2) {
            return;
        }
        fl = fl | 2;
        p->opened = fl;
        idx = 1;
        t = 0;
    }
    font = p->font;
    font[idx] = sub_0204e95c(0x66, -1, (s8)t);
    s.kind = 1;
    s.x = (s16)(right * 0xf + 1);
    s.y = 4;
    s.font = font[idx];
    s.cx = 0x20;
    s.cy = 0;
    s.w = 0xf;
    s.h = 0x11;
    s.unk20 = s.unk22 = 0;
    s.unk24 = 0x10a;
    s.unk26 = 0;
    s.unk28 = 0xffff;
    s.unk2c = 0;
    p->win[idx] = sub_0204f510(&s);
    func_ov13_022A8C44(p, id, right);
}

void func_ov13_022A8B24(Work *p, s32 right)
{
    WindowParam s;
    s8 *font;
    s32 idx;
    s32 t;
    u16 fl = p->opened;
    if (right == 0) {
        if (fl & 4) {
            return;
        }
        fl = fl | 4;
        p->opened = fl;
        idx = 2;
        t = 0;
    } else {
        if (fl & 8) {
            return;
        }
        fl = fl | 8;
        p->opened = fl;
        idx = 3;
        t = 0;
    }
    font = p->font;
    font[idx] = sub_0204e8d4(0x68, -1, (s8)t);
    s.kind = 0;
    s.x = (s16)(right * 0xf + 1);
    s.y = 5;
    s.font = font[idx];
    s.cx = (s16)(right * 0xf + 1);
    s.cy = 0x12;
    s.w = right * 2 + 0xe;
    s.h = right * 2 + 0xc;
    s.unk20 = s.unk22 = 0;
    if (right == 0) {
        s.unk24 = 0xffff;
        s.unk26 = 0x150;
    } else {
        s.unk24 = 0x10a;
        s.unk26 = 0;
    }
    s.unk28 = 0xffff;
    s.unk2c = 0;
    p->win[idx] = sub_0204f510(&s);
    func_ov13_022A905C(p, right);
}

/* the description of an entry */
void func_ov13_022A8C44(Work *p, s32 id, s32 right)
{
    u16 num[8];
    u16 names[5][2] = {
        {0x32, 0xffff}, {0x20, 0xffff}, {0x21, 0xffff}, {0x22, 0xffff}, {0x23, 0xffff}
    };
    Str2 unit[] = {{0x26, 0xffff}};
    s32 slot;
    s32 col;
    Info *info;
    u16 type;
    u16 msg;

    if (right == 0) {
        if (!(p->opened & 1)) {
            return;
        }
        slot = 0;
    } else {
        if (!(p->opened & 2)) {
            return;
        }
        slot = 1;
    }
    sub_0204fe74(p->win[slot], -1, -1, -1, -1, 0xffff);
    if (id == 0xffff) {
        sub_0204ff40(p->win[slot]);
        return;
    }

    col = 0;
    sub_02051724(p->win[slot], 3, 1, 10, 2, sub_0203defc((s16)id), (u16)(col * 2), 2, 0x80);
    col += 10;
    sub_02051724(p->win[slot], 2, 5, 7, 2, sub_0203d714(data_022AA55C, 0x25), (u16)(col * 2), 2, 0x80);
    col += 7;
    sub_02051724(p->win[slot], 2, 7, 7, 2, sub_0203d714(data_022AA55C, 0x26), (u16)(col * 2), 2, 0x80);
    col += 7;
    sub_02051724(p->win[slot], 2, 9, 4, 2, sub_0203d714(data_022AA55C, 0x27), (u16)(col * 2), 2, 0x80);
    col += 4;
    sub_02051724(p->win[slot], 2, 11, 8, 2, sub_0203d714(data_022AA55C, 0x28), (u16)(col * 2), 2, 0x80);
    col += 8;
    sub_02051724(p->win[slot], 12, 5, 2, 2, names[sub_020ce994((s16)id)], (u16)(col * 2), 2, 0x80);
    col += 2;
    sub_0203d86c(sub_020ce964((s16)id), 2, num, 0);
    __memcpy(&num[2], unit, sizeof(unit));
    sub_02051724(p->win[slot], 10, 7, 5, 2, num, (u16)(col * 2), 2, 0x80);
    col += 5;

    info = sub_020ce9f4(id);
    type = info->type & 0xff;
    if (type != 0) {
        if (type + 0x123 == 0x134) {
            msg = 0x142;
        } else {
            msg = type + 0x123;
        }
        sub_02051724(p->win[slot], 6, 9, 7, 2, sub_0203deb4(msg), (u16)(col * 2), 2, 0x88);
        col += 7;
    }
    if (info->power < 0) {
        num[0] = 0x18;
        num[1] = 0x18;
        num[2] = 0x18;
        num[3] = 0x18;
        num[4] = 0xffff;
    } else {
        sub_0203d86c(info->power, 4, num, 0);
    }
    sub_02051724(p->win[slot], 9, 11, 4, 2, num, (u16)(col * 2), 2, 0x88);
}

/* 0x022A905C: the rows of the left or right list */
void func_ov13_022A905C(Work *p, s32 page)
{
    s32 win;
    u32 i;
    s32 line;
    s32 x;

    if (page == 0) {
        if (!(p->opened & 4)) {
            return;
        }
        win = 2;
    } else {
        if (!(p->opened & 8)) {
            return;
        }
        win = 3;
    }
    sub_0204fe74(p->win[win], -1, -1, -1, -1, 0xffff);

    x = 0;
    if (page == 0) {
        for (i = 0; i < 5; i++) {
            line = i * 2 + 1;
            x = line * 0xe + 3;
            if (data_022ABA08[i].uid != 0) {
                sub_02051a04(p->win[win], 3, (s16)line, 9, 2, sub_0203defc((s16)data_022ABA08[i].id), (u16)(x * 2), 0, 0xc, 2, 0);
                sub_020cc7e0(i + 7, 1);
                if (sub_020cda0c(data_022ABA08[i].uid) != 0) {
                    sub_020cc7b4(i + 7, 1);
                } else {
                    sub_020cc7b4(i + 7, 0);
                }
            } else {
                sub_020cc7e0(i + 7, 0);
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (data_022ABA6C[i + p->top].uid != 0) {
                sub_02051724(p->win[win], 3, i * 2 + 1, 0xa, 2, sub_0203defc((s16)data_022ABA6C[i + p->top].id), (u16)(x * 2), 2, 0x80);
                x += 0xa;
                sub_020cc7e0(i + 0xc, 1);
                if (sub_020cda0c(data_022ABA6C[i + p->top].uid) != 0) {
                    sub_020cc7b4(i + 0xc, 1);
                } else {
                    sub_020cc7b4(i + 0xc, 0);
                }
            } else {
                sub_020cc7e0(i + 0xc, 0);
            }
        }
        if (p->topMax != 0) {
            sub_020cc7e0(6, 1);
            sub_020cc81c(6, 0xf0, 100 / (u16)(p->topMax + 1) * p->top + 0x2c);
        }
        sub_020cc7e0(0x12, 1);
        sub_020cc7b4(0x12, 2);
    }
}

/* 0x022A9334 */
void func_ov13_022A9334(Work *p, s32 right)
{
    u16 *f = &p->opened;
    s32 idx;
    u8 *win;
    if (right == 0) {
        if (!(*f & 1)) {
            return;
        }
        *f &= ~1;
        idx = 0;
    } else {
        if (!(*f & 2)) {
            return;
        }
        *f &= ~2;
        idx = 1;
    }
    win = p->win;
    sub_0204fe74(win[idx], -1, -1, -1, -1, 0xffff);
    sub_0204f384(p->font[idx]);
    sub_0204f99c(win[idx]);
}

/* 0x022A93C0 */
void func_ov13_022A93C0(Work *p, s32 right)
{
    u16 *f = &p->opened;
    u32 i;
    s32 idx;
    u8 *win;
    if (right == 0) {
        if (!(*f & 4)) {
            return;
        }
        i = 0;
        *f &= ~4;
        idx = 2;
        do {
            sub_020cc7e0((u16)(i + 7), 0);
            i++;
        } while (i < 5);
    } else {
        if (!(*f & 8)) {
            return;
        }
        i = 0;
        *f &= ~8;
        idx = 3;
        do {
            sub_020cc7e0((u16)(i + 0xc), 0);
            i++;
        } while (i < 6);
        sub_020cc7e0(6, 0);
        sub_020cc7e0(0x12, 0);
    }
    win = p->win;
    sub_0204fe74(win[idx], -1, -1, -1, -1, 0xffff);
    sub_0204f384(p->font[idx]);
    sub_0204f99c(win[idx]);
}

/* 0x022A94B4: input of the third screen; 1 = leave */
long func_ov13_022A94B4(Work *p)
{
    long row;
    u8 a0;
    u8 b0;
    u8 c0;
    unsigned long f1;
    unsigned long f2;
    long v;
    unsigned long key;
    unsigned long lim;
    unsigned long x;
    u16 pos;
    int i;
    u16 *v1;
    u16 *v2;
    u16 *v3;
    Entry ta;
    Entry tb;

    f1 = sub_02080abc();
    f2 = sub_02080aec();
    a0 = p->left;
    b0 = p->right;
    c0 = p->top;

    switch (p->state) {
    case 0:
        func_ov13_022A5A24(p, 4);
        sub_020cc7e0(5, 1);
        sub_020cc7b4(5, 0);
        p->state = 1;
        break;

    case 1:
        v = sub_02055d70(data_022AB2B8, 7);
        row = 0xff;
        if ((v & 0xff00) != 0xff00) {
            row = (v >> 8) & 0xff;
            switch (row) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                if ((unsigned long)row <= (u8)(p->leftCount - 1)) {
                    p->left = row;
                    row = 5;
                } else {
                    row = 0xff;
                }
                break;
            case 5:
            case 6:
                break;
            }
        } else {
            key = v & 0xff;
            if (key != 0xff) {
                if (key < p->leftCount) {
                    row = 0xfe;
                    if (p->left != key) {
                        p->left = key;
                    }
                }
            } else if (sub_02080abc() & 1) {
                if (p->left < p->leftCount) {
                    row = 5;
                } else {
                    row = 6;
                }
            } else if (sub_02080abc() & 2) {
                row = 6;
            }
        }
        if (row == 5) {
            sub_020cc7b4(0, 1);
            sub_020cc7b4(1, 3);
            sub_020cc7e0(2, 1);
            sub_020cc7e0(3, 1);
            sub_020cc7b4(2, 0);
            sub_020cc7b4(3, 2);
            sub_020cc7e0(5, 0);
            p->state = 2;
            func_ov13_022A5A24(p, 5);
            func_ov13_022A8A1C(p, data_022ABA6C[p->right + p->top].id, 1);
            func_ov13_022A8B24(p, 1);
            sub_0204bfa4(1);
        } else if (row == 6) {
            p->state = 5;
        } else if (f2 & 0x40) {
            if (--p->left == 0xff) {
                if (f1 & 0x40) {
                    p->left = p->leftCount;
                } else {
                    p->left = 0;
                }
            }
        } else if (f2 & 0x80) {
            p->left++;
            if (p->left > p->leftCount) {
                if (f1 & 0x80) {
                    p->left = 0;
                } else {
                    p->left = p->leftCount;
                }
            }
        }
        if (p->left != a0 || p->right != b0 || p->top != c0) {
            sub_0204bfa4(0);
            func_ov13_022A8C44(p, data_022ABA08[p->left].id, 0);
        }
        if (p->left < p->leftCount) {
            sub_020cc7b4(5, 0);
            sub_020cc7e0(0, 1);
            sub_020cc7e0(1, 1);
            sub_020cc81c(0, 0x10, (p->left << 4) + 0x30);
            sub_020cc81c(1, 0x70, (p->left << 4) + 0x30);
        } else {
            sub_020cc7b4(5, 1);
            sub_020cc7e0(0, 0);
            sub_020cc7e0(1, 0);
        }
        break;

    case 2:
        if (sub_02055d70(data_022AB2F0, 8) == 0xffff) {
            p->state = 3;
        }
        break;

    case 3:
        v = sub_02055d70(data_022AB2F0, 8);
        lim = p->rightCount;
        if (lim > 6) {
            lim = 6;
        }
        row = 0xff;
        if ((v & 0xff00) != 0xff00) {
            row = (v >> 8) & 0xff;
            switch (row) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                p->right = row;
                row = 6;
                break;
            case 6:
                row = 6;
                break;
            case 7:
                row = 0xff;
                break;
            }
        } else {
            key = v & 0xff;
            if (key != 0xff) {
                row = key;
                if ((long)key < (long)lim) {
                    if (p->right != key) {
                        p->right = key;
                        sub_0204bfa4(0);
                    }
                } else if (key == 7) {
                    x = sub_0208119c();
                    if (x >= 0x30 && x <= 0x94) {
                        pos = x - 0x30;
                        p->top = pos / (100 / (p->topMax + 1));
                        if (p->top > p->topMax) {
                            p->top = p->topMax;
                        }
                    }
                    row = 0xfe;
                } else {
                    row = 0xfe;
                }
            } else if (sub_02080abc() & 1) {
                row = 6;
            } else if (sub_02080abc() & 2) {
                row = 7;
            }
        }
        if (row == 6) {
            p->state = 4;
            sub_0204bfa4(1);
        } else if (row == 7) {
            sub_020cc7e0(2, 0);
            sub_020cc7e0(3, 0);
            sub_020cc7b4(0, 0);
            sub_020cc7b4(1, 2);
            p->state = 0;
            func_ov13_022A9334(p, 1);
            func_ov13_022A93C0(p, 1);
            func_ov13_022A8C44(p, data_022ABA08[p->left].id, 0);
            func_ov13_022A5A24(p, 4);
            sub_0204bfa4(3);
            return 0;
        } else if ((f2 & 0x20) && row == 0xff) {
            if (p->top > 6) {
                p->top -= 6;
            } else {
                p->top = 0;
                p->right = 0;
            }
        } else if (f2 & 0x10) {
            if (p->top <= p->topMax - 6) {
                p->top += 6;
            } else {
                p->top = p->topMax;
                p->right = 5;
            }
        } else if (f2 & 0x40) {
            if (p->right == 0) {
                if (p->top == 0) {
                    if (f1 & 0x40) {
                        p->right = 5;
                        p->top = p->topMax;
                    }
                } else {
                    p->top--;
                    p->right = 0;
                }
            } else {
                p->right--;
            }
        } else if (f2 & 0x80) {
            if (p->right >= 5) {
                if (p->top >= p->topMax) {
                    if (f1 & 0x80) {
                        p->right = 0;
                        p->top = 0;
                    }
                } else {
                    p->right = 5;
                    p->top++;
                }
            } else {
                p->right++;
            }
        }
        if (p->left != a0 || p->right != b0 || p->top != c0) {
            sub_0204bfa4(0);
            func_ov13_022A8C44(p, data_022ABA6C[p->right + p->top].id, 1);
            func_ov13_022A905C(p, 1);
        }
        sub_020cc81c(2, 0x88, (p->right << 4) + 0x30);
        sub_020cc81c(3, 0xe8, (p->right << 4) + 0x30);
        break;

    case 4:
        ta = data_022ABA08[a0];
        tb = data_022ABA6C[p->right + p->top];
        data_022ABA08[p->left] = tb;
        data_022ABA6C[p->right + p->top] = ta;
        func_ov13_022A9334(p, 1);
        func_ov13_022A93C0(p, 1);
        func_ov13_022A905C(p, 0);
        func_ov13_022A8C44(p, data_022ABA08[p->left].id, 0);
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(3, 0);
        sub_020cc7b4(0, 0);
        sub_020cc7b4(1, 2);
        p->state = 0;
        break;

    case 5:
        sub_020cc7b4(5, 0);
        sub_020cc7e0(0, 0);
        sub_020cc7e0(1, 0);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(3, 0);
        v1 = sub_0203d714(data_022AA55C, 0x22);
        v2 = sub_0203d714(data_022AA55C, 0x17);
        v3 = sub_0203d714(data_022AA55C, 0x18);
        sub_0202d068(3, v1, v2, v3, 0xb, 0xc, 0xf);
        p->state = 6;
        break;

    case 6:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        switch (v) {
        case 0:
            sub_0202cb34();
            for (i = 0; i < 5; i++) {
                if (data_022ABA08[i].uid != 0) {
                    sub_020cdea4(data_022ABA08[i].uid);
                }
            }
            for (i = 0; i < 0x32; i++) {
                if (sub_020cdda0(g_021357C8.items, data_022ABA6C[i].uid) == 0) {
                    sub_020cde3c(data_022ABA6C[i].id);
                }
            }
            return 1;
        case 1:
            sub_0202cb34();
            p->state = 0;
            break;
        }
        break;
    }
    return 0;
}

/* ---- the tasks that open the screens ---- */
/* 0x022A9E74 */
void func_ov13_022A9E74(u8 fade, u16 item)
{
    ShowTask *p = sub_02082320(func_ov13_022A9EF4, 0x127);
    p->end = func_ov13_022A9EC8;
    p->state = 0;
    p->delay = 0;
    p->item = item;
    p->fade = fade;
    if (fade == 0xff) {
        return;
    }
    sub_0203e950(fade);
}

/* 0x022A9EC8 */
void func_ov13_022A9EC8(void)
{
    ShowTask *p = sub_0208245c();
    sub_0202a610(1);
    sub_0202a610(3);
    func_022034D0();
    sub_0203ebc4(p->fade);
}

/* 0x022A9EF4 */
void func_ov13_022A9EF4(void)
{
    ShowTask *p = sub_0208245c();
    s32 st;
    s32 t;
    u16 buf[8];

    t = p->delay;
    if (t > 0) {
        p->delay = t - 1;
        return;
    }
    st = p->state;
    switch (st) {
    case 0:
        sub_0201a154(buf, 0xFFFF, 0xe);
        buf[0] = p->item;
        sub_020cc888(buf, 0);
        if (p->item <= 0x55) {
            sub_020cb754(3);
        } else {
            sub_020cb754(2);
        }
        p->state = 500;
        break;
    case 500:
        if (sub_020cb970() != 0) {
            p->state = 0x2710;
        }
        break;
    case 0x2710:
        sub_020823d8(p);
        break;
    }
}

/* 0x022A9FC4 */
void func_ov13_022A9FC4(u8 fade)
{
    LearnTask *p = sub_02082320(func_ov13_022AA040, 0x127);
    p->end = func_ov13_022AA010;
    p->state = 0;
    p->delay = 0;
    p->fade = fade;
    if (fade == 0xff) {
        return;
    }
    sub_0203e950(fade);
}

/* 0x022AA010 */
void func_ov13_022AA010(void)
{
    LearnTask *p = sub_0208245c();
    sub_0202a610(1);
    sub_0202a610(3);
    sub_020344e4();
    func_022034D0();
    sub_0203ebc4(p->fade);
}

/* 0x022AA040: every Digimon that has learned moves gets them; the ones without room open the first screen */
void func_ov13_022AA040(void)
{
    LearnTask *p;
    s32 i;
    s32 j;
    s32 k;
    s32 v;

    p = sub_0208245c();
    if (p->delay > 0) {
        p->delay--;
        return;
    }
    switch (p->state) {
    case 0:
        p->flags = 0;
        if (sub_02034664() == 0) {
            p->state = 0x2710;
            return;
        }
        if (func_ov13_022AA410() == 0) {
            p->state = 0x1f4;
            return;
        }
        p->slot = 0;
        p->state = 0x258;
        break;
    case 0x1f4:
        k = 0;
        j = 0;
        do {
            if (sub_02034698(k) != 0) {
                i = j;
                do {
                    func_ov13_022AA4A8(k, sub_020346c8(k, i));
                    i++;
                } while (i < 4);
            }
            k++;
        } while (k < 0x28);
        p->state = 0x2710;
        break;
    case 0x258:
        for (i = 0; i < 7; i++) {
            p->list[i] = 0xffff;
        }
        p->count = 0;
        if (p->slot < 0x28) {
            k = 0;
            v = -1;
            do {
                if (*(s32 *)sub_02032b4c(p->slot) != 0) {
                    j = k;
                    do {
                        s32 e = sub_020346c8(p->slot, j);
                        if (func_ov13_022AA4A8(p->slot, e) == v) {
                            p->list[p->count++] = e;
                        }
                        j++;
                    } while (j < 4);
                    if (p->count != 0) {
                        p->state++;
                        break;
                    }
                }
                p->slot++;
            } while (p->slot < 0x28);
        }
        if (p->count == 0) {
            p->state = 0x2710;
        }
        break;
    case 0x259:
        if (p->flags & 1) {
            p->state = 0x25b;
            return;
        }
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        p->state++;
        break;
    case 0x25a:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_022036C8();
        sub_020664ac();
        p->state++;
        break;
    case 0x25b:
        sub_0202de40();
        sub_0202de5c();
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c68();
        sub_02061c88();
        sub_02060524();
        func_021FEE9C();
        func_02200C94();
        p->flags |= 1;
        p->state = 0x2bc;
        break;
    case 0x2bc:
        sub_0202a610(6);
        data_021F7C24 = 0;
        sub_020cc888(p->list, sub_02032b4c(p->slot));
        sub_020cc2bc();
        p->state++;
        break;
    case 0x2bd:
        if (data_021F7C24 != 0x40) {
            return;
        }
        p->slot++;
        p->state = 0x258;
        break;
    case 0x2710:
        if (!(p->flags & 1)) {
            sub_020823d8(p);
            break;
        }
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202de40();
        sub_0202de5c();
        p->state++;
        break;
    case 0x2711:
        sub_0202eb88(1);
        sub_0202eb88(2);
        func_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        p->state++;
        break;
    case 0x2712:
        if (sub_0204cf44() == 0) {
            sub_020823d8(p);
        }
        break;
    }
}

/* 0x022AA410: 1 = a Digimon would have more than four moves */
s32 func_ov13_022AA410(void)
{
    s32 i = 0;
    do {
        s32 v = *(s32 *)sub_02032b4c(i);
        if (v != 0) {
            s32 a = sub_02034698(i);
            s32 b = func_ov13_022AA464(v);
            if (a + b > 4) {
                return 1;
            }
        }
        i++;
    } while (i < 0x28);
    return 0;
}

/* 0x022AA464: number of moves of the Digimon */
s32 func_ov13_022AA464(s32 id)
{
    s32 n = 0;
    u8 *p = sub_02032ae4(id);
    if (p != NULL) {
        s32 i = 0;
        u16 *a = (u16 *)p;
        do {
            u16 v = a[i + 0x2a];
            i++;
            if (v != 0xFFFF) {
                n++;
            }
        } while (i < 4);
    }
    return n;
}

/* 0x022AA4A8: puts a move into the first free place; -1 = no room */
s32 func_ov13_022AA4A8(s32 slot, s32 move)
{
    s32 i;
    s32 n;
    Mon *p;

    if (move == 0xffff) {
        return 0;
    }
    n = 0;
    p = sub_02032b4c(slot);
    if (p == NULL) {
        return n;
    }
    if (p->id != 0) {
        for (i = 0; i < 4; i++) {
            n++;
            if (move == p->moves[i]) {
                break;
            }
            if (p->moves[i] == 0xffff) {
                p->moves[i] = move;
                break;
            }
        }
        if (i == 4) {
            return -1;
        }
    }
    return n;
}
