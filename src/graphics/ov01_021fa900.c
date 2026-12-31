/* Overlay 1, first file, made from src\ov01\func_<ADDR>.c: 39 functions 0x021FA900-0x021FC2A8. The map pictures' windows.
 * .rodata 0x02200030-0x022000BC, .data 0x02201B20-0x02201B74, .bss 0x02207540. The file names stand in
 * ov01_data_022000bc.c. Needs -str noreuse: the ROM holds the folder name seven times, once for each function. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov01.h"
#include "shared/arm9_args.h"

/* One entry of DAT_022000BC (161 entries, one per map id): the file names of one map. Field names are guesses. */
typedef struct {
    const char *const *screens; /* 0x00: one per screen */
    const char *const *images;  /* 0x04: one per bitmap */
    const char *palette;        /* 0x08 */
    const char *cell;           /* 0x0C */
} MapFiles;
/* Loaded cell file of one map (DAT_022081E4). */
typedef struct {
    u16 unk0;
    u16 kind;               /* 0x02: 1 = one bitmap per entry of count */
    u16 unk4;
    u16 count;              /* 0x06 */
    u16 unk8;
    u16 width;              /* 0x0A */
    u16 height;             /* 0x0C */
    u8 keys[2];             /* 0x0E: 8 byte animation keys */
} MapCell;
typedef struct {
    u8 pad0[0x10];
    u32 size;               /* 0x10 */
    u8 *data;               /* 0x14 */
} Bitmap021FBE10;
typedef struct {
    u8 pad0[0xc];
    const void *raw;        /* 0x0C: the colours */
} MapPalette;
/* The 0xF0 byte window object, 16 per screen. */
typedef struct {
    s16 x;
    s16 y;
    u16 h4;
    u16 h6;
    u32 flags;              /* 0x08 */
    u16 id;                 /* 0x0C: map id */
    u16 hE;
    u32 slot;               /* 0x10 */
    s16 frame;              /* 0x14 */
    s16 shown;
    s16 timer;
    s16 last;
    s16 key;
    u16 bank;               /* 0x1E */
    s16 tile;               /* 0x20 */
    u16 unk22;
    Bitmap021FBE10 *bitmaps[16]; /* 0x24 */
    u8 *screens[32];        /* 0x64 */
    MapCell *image;        /* 0xE4 */
    u8 *keys;               /* 0xE8 */
    MapPalette *palette;    /* 0xEC */
} Window;

/* .bss 0x02207540..0x0221A94D. The five small ones have a start value: the ROM reaches them through one literal, the start of
 * the section, and they stand first, sorted by size. The arrays have none: a literal each, last defined = first in memory */
u8 DAT_02207540 = 0;        /* the windows' offset is switched off */
s16 DAT_02207542 = 0;       /* offset y */
s16 DAT_02207544 = 0;       /* offset x */
void *DAT_0220754C = 0;     /* the two tasks */
void *DAT_02207548 = 0;
s8 DAT_0221A8AC[161];
s8 DAT_0221A808[161];
u8 *DAT_02215788[161][32];
void *DAT_02210708[161][32];
void *DAT_0220DEC8[161][16];
Bitmap021FBE10 *DAT_0220B688[161][16];
Window DAT_0220A788[16];
Window DAT_02209888[16];
s16 DAT_02208E78[161][8];
s16 DAT_02208468[161][8];
MapCell *DAT_022081E4[161];
void *DAT_02207F60[161];
MapPalette *DAT_02207CDC[161];
s16 DAT_02207B9A[161];
s16 DAT_02207A58[161];
u16 DAT_02207916[161];
u16 DAT_022077D4[161];
s16 DAT_02207692[161];
s16 DAT_02207550[161];
/* .rodata: the memory of the four backgrounds of a screen, by Window.bank. Main and sub screen, both screens twice */
void *(*const DAT_02200030[4])(void) = { sub_02002500, sub_020024ac, sub_02002434, sub_0200238c };
void *(*const DAT_02200040[4])(void) = { sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c };
void *(*const DAT_02200050[8])(void) = {
    sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c, sub_02002500, sub_020024ac, sub_02002434, sub_0200238c,
};
void *(*const DAT_02200070[8])(void) = {
    sub_02002500, sub_020024ac, sub_02002434, sub_0200238c, sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c,
};
/* These 44 bytes stand in the ROM behind the four tables; no code of any module refers to them. UNDECIDABLE:
 * their type (or types), because nothing reads them; as numbers of 16 bits they are all small */
const u16 DAT_02200090[22] = { 0, 0, 0, 14, 11, 1, 4, 0, 0, 0, 0, 1, 0, 8, 0, 11, 1, 2, 0, 11, 1, 27 };
extern const MapFiles DAT_022000BC[161];

s32 func_ov01_021FAD70(u16 id, u16 slot, u16 layer, MapCell *desc);
s32 func_ov01_021FAEDC(u16 id, u16 slot, u16 layer, MapCell *desc);
s16 func_ov01_021FB02C(s32 a, s32 b);
s16 func_ov01_021FB044(s32 a, s32 b);
void func_ov01_021FB05C(u16 set, MapCell *msg);
void func_ov01_021FB128(u16 set, MapCell *msg);
void func_ov01_021FB1F4(s32 param_1);
void func_ov01_021FB274(s32 param_1, s32 param_2);
void func_ov01_021FB34C(s32 param_1, s32 param_2);
u16 func_ov01_021FB424(s32 idx);
u16 func_ov01_021FB438(s32 idx);
void func_ov01_021FB44C(s32 id);
void func_ov01_021FBB4C(u32 id);
void func_ov01_021FBC38(u32 param_1);
void func_ov01_021FBCF4(u32 idx);
void func_ov01_021FBD20(u32 idx);
void func_ov01_021FBD4C(void);
void func_ov01_021FBD6C(void);
void func_ov01_021FBD8C(void);
void func_ov01_021FBDA0(void);
void *func_ov01_021FBDB4(Window *p);
void func_ov01_021FBE10(void);
void func_ov01_021FC024(void);

typedef struct {
    u8 layer;
    u8 unk1;
    u16 pal;
    u16 unk4;
    s16 x0;
    s16 y0;
    s16 unkA;
    s16 unkC;
    s16 x1;
    s16 y1;
    u8 unk12[2];
    void *data;
    u16 w;
    u16 h;
} Ov01Bg;
typedef struct {
    u32 w0;
    u8 *w4;
    u8 *w8;
    u32 wc;
    u32 w10;
    u16 h14;
    u16 h16;
} Ov01Obj;
typedef struct {
    u8 layer;
    u16 unk2;
    u16 unk4;
    s16 x;
    s16 y;
    u16 unkA;
    u16 unkC;
    u16 width;
    u16 height;
    void *data;
    u16 cols;
    u16 rows;
} LayerParam021FBB4C;
typedef struct {
    u8 b0;
    u8 p1;
    u16 h2;
    u16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    u8 *w14;
    u16 h18;
    u16 h1a;
} Ov01WBuf38;
typedef struct {
    u16 unk0;
    u16 frame;
    u16 blendA;
    u16 blendB;
} Key021FBE10;
typedef struct {
    u8 layer;
    u16 unk2;
    u16 unk4;
    s16 x;
    s16 y;
    u16 unkA;
    u16 unkC;
    u16 width;
    u16 height;
    void *data;
    u16 cols;
    u16 rows;
} LayerParam021FBE10;
typedef struct {
    u32 unk0;
    u8 *src;
    u8 *dst;
    u32 unkC;
    u32 unk10;
    u16 size;
    u16 unk16;
} LoadParam021FBE10;
typedef struct {
    u32 w0;
    u8 *w4;
    u8 *w8;
    u32 wc;
    u32 w10;
    u16 h14;
    u16 h16;
} Ov01WBuf24;

/* 0x021FA900 */
void func_ov01_021FA900(void)
{
    if (sub_0207d864(6) != 0) {
        return;
    }
    sub_0207d83c(6);
    __builtin__clear(DAT_02209888, 0xf00);
    __builtin__clear(DAT_0220A788, 0xf00);
    __builtin__clear(DAT_0220DEC8, 0x2840);
    __builtin__clear(DAT_0220B688, 0x2840);
    sub_0201a154(DAT_02208E78, -1, 0xa10);
    sub_0201a154(DAT_02208468, -1, 0xa10);
    sub_0201a154(DAT_02207692, 0, 0x142);
    sub_0201a154(DAT_0221A8AC, -1, 0xa1);
    sub_0201a154(DAT_0221A808, -1, 0xa1);
    __builtin__clear(DAT_02210708, 0x5080);
    __builtin__clear(DAT_02215788, 0x5080);
    sub_0201a154(DAT_02207B9A, 0, 0x142);
    __builtin__clear(DAT_022081E4, 0x284);
    sub_0201a154(DAT_02207A58, 0, 0x142);
    __builtin__clear(DAT_02207CDC, 0x284);
    __builtin__clear(DAT_02207CDC, 0x284);
    sub_0201a154(DAT_02207916, 0xff, 0x142);
    sub_0201a154(DAT_022077D4, 0xff, 0x142);
    sub_0201a154(DAT_02207550, 0, 0x142);
    DAT_02207548 = 0;
    DAT_0220754C = 0;
    DAT_02207544 = 0;
    DAT_02207542 = 0;
    DAT_02207540 = 0;
}

/* 0x021FABA0 */
void func_ov01_021FABA0(void)
{
    u8 *p;
    func_ov01_021FA900();
    p = sub_02082320(func_ov01_021FBE10, 0x123);
    DAT_02207548 = p;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FBD8C;
    func_ov01_021FFC28();
}

/* 0x021FABDC */
void func_ov01_021FABDC(void)
{
    u8 *p;
    func_ov01_021FA900();
    p = sub_02082320(func_ov01_021FC024, 0x123);
    DAT_0220754C = p;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FBDA0;
}

/* 0x021FAC14 */
void func_ov01_021FAC14(void)
{
    sub_020823d8(DAT_02207548);
    func_ov01_021FFC60();
}

/* 0x021FAC30 */
void func_ov01_021FAC30(void)
{
    sub_020823d8(DAT_0220754C);
}

/* 0x021FAC48 */
void func_ov01_021FAC48(u16 a, u16 b, u16 c)
{
    func_ov01_021FB1F4(a);
    func_ov01_021FAD70(a, 0, b, DAT_022081E4[a]);
    func_ov01_021FB05C(a, DAT_022081E4[a]);
    func_ov01_021FB274(a, c);
}

/* 0x021FAC98 */
void func_ov01_021FAC98(u16 a, u16 b, u16 c)
{
    func_ov01_021FB1F4(a);
    func_ov01_021FAEDC(a, 0, b, DAT_022081E4[a]);
    func_ov01_021FB128(a, DAT_022081E4[a]);
    func_ov01_021FB34C(a, c);
}

/* 0x021FACE8 */
void func_ov01_021FACE8(u16 idx)
{
    DAT_02207692[idx] = 0;
    DAT_02207B9A[idx] = 0;
    DAT_02207550[idx] = 0;
    DAT_02207A58[idx] = 0;
    func_ov01_021FB44C(idx);
}

/* 0x021FAD2C */
void func_ov01_021FAD2C(u16 idx)
{
    DAT_02207692[idx] = 0;
    DAT_02207B9A[idx] = 0;
    DAT_02207550[idx] = 0;
    DAT_02207A58[idx] = 0;
    func_ov01_021FB44C(idx);
}

/* 0x021FAD70 */
s32 func_ov01_021FAD70(u16 id, u16 slot, u16 layer, MapCell *desc)
{
    char name[0x40];
    s32 count;
    s32 i = 0;

    if (desc->kind == 1) {
        count = desc->count;
    } else {
        count = 1;
    }
    for (; i < count; i++) {
        if (DAT_0220B688[id][i] == NULL) {
            sub_0207df58(name, "/dat/bgeff/", DAT_022000BC[id].images[i]);
            sub_0207dd30(&DAT_0220DEC8[id][i], name);
            sub_020c7a10(DAT_0220DEC8[id][i], &DAT_0220B688[id][i]);
        }
    }
    if (DAT_02208E78[id][layer] == -1) {
        Bitmap021FBE10 *image = DAT_0220B688[id][0];

        if (image->size >> 5 == 0x400) {
            image->size -= 0x80;
        }
        DAT_02208E78[id][layer] = sub_0204b8e4(slot, DAT_0220B688[id][0]->size >> 5);
    }
    if (DAT_0221A8AC[id] == -1) {
        DAT_0221A8AC[id] = slot;
    }
    DAT_02207692[id]++;
    return DAT_02208E78[id][layer];
}

/* 0x021FAEDC */
s32 func_ov01_021FAEDC(u16 id, u16 slot, u16 layer, MapCell *desc)
{
    char name[0x40];
    s32 count;
    s32 i = 0;

    if (desc->kind == 1) {
        count = desc->count;
    } else {
        count = 1;
    }
    for (; i < count; i++) {
        if (DAT_0220B688[id][i] == NULL) {
            sub_0207df58(name, "/dat/bgeff/", DAT_022000BC[id].images[i]);
            sub_0207dd30(&DAT_0220DEC8[id][i], name);
            sub_020c7a10(DAT_0220DEC8[id][i], &DAT_0220B688[id][i]);
        }
    }
    if (DAT_02208468[id][layer] == -1) {
        DAT_02208468[id][layer] = sub_0204b90c(slot, DAT_0220B688[id][0]->size >> 5);
    }
    if (DAT_0221A808[id] == -1) {
        DAT_0221A808[id] = slot;
    }
    DAT_02207692[id]++;
    return DAT_02208468[id][layer];
}

/* 0x021FB02C */
s16 func_ov01_021FB02C(s32 a, s32 b)
{
    return DAT_02208E78[a][b];
}

/* 0x021FB044 */
s16 func_ov01_021FB044(s32 a, s32 b)
{
    return DAT_02208468[a][b];
}

/* 0x021FB05C */
void func_ov01_021FB05C(u16 set, MapCell *msg)
{
    s32 i = 0;
    s32 n;
    char name[0x40];

    if (msg->kind == 0) {
        n = msg->count;
    } else {
        n = 1;
    }
    for (; i < n; i++) {
        if (DAT_02215788[set][i] == 0) {
            sub_0207df58(name, "/dat/bgeff/", DAT_022000BC[set].screens[i]);
            sub_0207dd30(&DAT_02210708[set][i], name);
            sub_020c7b20(DAT_02210708[set][i], &DAT_02215788[set][i]);
        }
    }
    DAT_02207B9A[set]++;
}

/* 0x021FB128 */
void func_ov01_021FB128(u16 set, MapCell *msg)
{
    s32 i = 0;
    s32 n;
    char name[0x40];

    if (msg->kind == 0) {
        n = msg->count;
    } else {
        n = 1;
    }
    for (; i < n; i++) {
        if (DAT_02215788[set][i] == 0) {
            sub_0207df58(name, "/dat/bgeff/", DAT_022000BC[set].screens[i]);
            sub_0207dd30(&DAT_02210708[set][i], name);
            sub_020c7b20(DAT_02210708[set][i], &DAT_02215788[set][i]);
        }
    }
    DAT_02207B9A[set]++;
}

/* 0x021FB1F4 */
void func_ov01_021FB1F4(s32 param_1)
{
    char buf[0x40];

    if (DAT_022081E4[param_1] == 0 && DAT_02207A58[param_1] == 0) {
        sub_0207df58(buf, "/dat/bgeff/", DAT_022000BC[param_1].cell);
        sub_0207dd30(&DAT_022081E4[param_1], buf);
    }
    DAT_02207A58[param_1]++;
}

/* 0x021FB274 */
void func_ov01_021FB274(s32 param_1, s32 param_2)
{
    char auStack_50[0x40];

    if (DAT_02207CDC[param_1] == 0 && DAT_02207550[param_1] == 0) {
        sub_0207df58(auStack_50, "/dat/bgeff/", DAT_022000BC[param_1].palette);
        sub_0207dd30(&DAT_02207F60[param_1], auStack_50);
        sub_020c7ad0(DAT_02207F60[param_1], &DAT_02207CDC[param_1]);
    }
    if (DAT_02207916[param_1] == 0xffff) {
        DAT_02207916[param_1] = (s16)param_2;
        sub_0204cba0(param_2 << 4, 0x10, DAT_02207CDC[param_1]->raw);
    }
    DAT_02207550[param_1]++;
}

/* 0x021FB34C */
void func_ov01_021FB34C(s32 param_1, s32 param_2)
{
    char auStack_50[0x40];

    if (DAT_02207CDC[param_1] == 0 && DAT_02207550[param_1] == 0) {
        sub_0207df58(auStack_50, "/dat/bgeff/", DAT_022000BC[param_1].palette);
        sub_0207dd30(&DAT_02207F60[param_1], auStack_50);
        sub_020c7ad0(DAT_02207F60[param_1], &DAT_02207CDC[param_1]);
    }
    if (DAT_022077D4[param_1] == 0xffff) {
        DAT_022077D4[param_1] = (s16)param_2;
        sub_0204cbb4(param_2 << 4, 0x10, DAT_02207CDC[param_1]->raw);
    }
    DAT_02207550[param_1]++;
}

/* 0x021FB424 */
u16 func_ov01_021FB424(s32 idx)
{
    return DAT_02207916[idx];
}

/* 0x021FB438 */
u16 func_ov01_021FB438(s32 idx)
{
    return DAT_022077D4[idx];
}

/* 0x021FB44C */
void func_ov01_021FB44C(s32 id)
{
    s32 i;
    void *block;

    DAT_02207692[id]--;
    if (DAT_02207692[id] <= 0) {
        DAT_02207692[id] = 0;
        for (i = 0; i < 16; i++) {
            if (DAT_0220B688[id][i] != 0) {
                block = DAT_0220DEC8[id][i];
                if (block != 0) {
                    sub_020807cc();
                }
                sub_020c6d28(g_0218EA0C, block);
                DAT_0220DEC8[id][i] = 0;
                DAT_0220B688[id][i] = 0;
            }
        }
        if (DAT_0220B688[id][0] == 0) {
            for (i = 0; i < 8; i++) {
                sub_0204b934(0, DAT_02208E78[id][i]);
                sub_0204b99c(0, DAT_02208468[id][i]);
                DAT_02208E78[id][i] = -1;
                DAT_02208468[id][i] = -1;
            }
            DAT_0221A8AC[id] = -1;
            DAT_0221A808[id] = -1;
        }
    }
    DAT_02207B9A[id]--;
    if (DAT_02207B9A[id] <= 0) {
        DAT_02207B9A[id] = 0;
        for (i = 0; i < 32; i++) {
            if (DAT_02215788[id][i] != 0) {
                block = DAT_02210708[id][i];
                if (block != 0) {
                    sub_020807cc();
                }
                sub_020c6d28(g_0218EA0C, block);
                DAT_02210708[id][i] = 0;
                DAT_02215788[id][i] = 0;
            }
        }
    }
    DAT_02207A58[id]--;
    if (DAT_02207A58[id] <= 0) {
        DAT_02207A58[id] = 0;
        block = DAT_022081E4[id];
        if (block != 0) {
            if (block != 0) {       /* tested twice in the ROM (beq; beq) */
                sub_020807cc();
            }
            sub_020c6d28(g_0218EA0C, block);
            DAT_022081E4[id] = 0;
        }
    }
    DAT_02207550[id]--;
    if (DAT_02207550[id] <= 0) {
        DAT_02207550[id] = 0;
        if (DAT_02207CDC[id] != 0) {
            block = DAT_02207F60[id];
            if (block != 0) {
                sub_020807cc();
            }
            sub_020c6d28(g_0218EA0C, block);
            DAT_02207F60[id] = 0;
            DAT_02207CDC[id] = 0;
            DAT_02207916[id] = -1;
            DAT_022077D4[id] = -1;
        }
    }
}

/* 0x021FB6F8 */
void func_ov01_021FB6F8(u16 a0, s32 a1, s16 a2, s16 a3, u16 a4, u32 a5)
{
    Ov01Bg b;
    Ov01Obj o = {0};
    Window *e;
    u8 fb;

    if (a5 >= 0x10) {
        return;
    }
    if ((DAT_02209888[a5].flags & 1) != 0) {
        func_ov01_021FBB4C(a5);
    }
    e = &DAT_02209888[a5];
    e->flags |= 1;
    e->id = a0;
    e->slot = a5;
    e->x = a2;
    e->y = a3;
    e->h4 = a2;
    e->h6 = a3;
    e->frame = 0;
    e->shown = 0;
    e->timer = 0;
    e->last = a4;
    e->key = 0;
    e->bank = DAT_0221A8AC[e->id];
    e->tile = func_ov01_021FB02C(e->id, a1);
    e->unk22 = func_ov01_021FB424(e->id);
    sub_0201a0e8(e->bitmaps, DAT_0220B688[e->id], 0x40);
    sub_0201a0e8(e->screens, DAT_02215788[e->id], 0x80);
    fb = DAT_02207540;
    b.layer = 0;
    e->image = DAT_022081E4[e->id];
    e->keys = e->image->keys;
    e->palette = DAT_02207CDC[e->id];
    b.pal = e->tile;
    b.unk4 = e->unk22;
    b.x0 = e->x + (fb == 0 ? DAT_02207544 : 0);
    b.y0 = e->y + (fb != 0 ? 0 : DAT_02207542);
    b.unkA = 0;
    b.unkC = 0;
    b.x1 = e->image->width;
    b.y1 = e->image->height;
    b.data = DAT_02215788[a0][0] + 0xc;
    b.w = 0x20;
    b.h = 0x20;
    sub_0204a3a4(&b);
    o.w4 = DAT_0220B688[e->id][0]->data;
    o.w8 = (u8 *)DAT_02200030[e->bank]() + (e->tile << 5);
    o.h14 = DAT_0220B688[e->id][0]->size;
    sub_02049f5c(&o);
}

/* 0x021FB938 */
void func_ov01_021FB938(u16 a0, s32 a1, s16 a2, s16 a3, u16 a4, u32 a5)
{
    Ov01Bg b;
    Ov01Obj o = {0};
    Window *e;
    Ov01Bg *pb;
    u8 *t;

    if (a5 >= 0x10) {
        return;
    }
    if ((DAT_0220A788[a5].flags & 1) != 0) {
        func_ov01_021FBC38(a5);
    }
    e = &DAT_0220A788[a5];
    pb = &b;
    e->flags |= 1;
    e->id = a0;
    e->slot = a5;
    e->x = a2;
    e->y = a3;
    e->h4 = a2;
    e->h6 = a3;
    e->frame = 0;
    e->shown = 0;
    e->timer = 0;
    e->last = a4;
    e->key = 0;
    e->bank = DAT_0221A808[e->id];
    e->tile = func_ov01_021FB044(e->id, a1);
    e->unk22 = func_ov01_021FB438(e->id);
    sub_0201a0e8(e->bitmaps, DAT_0220B688[e->id], 0x40);
    sub_0201a0e8(e->screens, DAT_02215788[e->id], 0x80);
    e->image = DAT_022081E4[e->id];
    e->keys = e->image->keys;
    e->palette = DAT_02207CDC[e->id];
    pb->unkA = 0;
    pb->unkC = 0;
    pb->layer = e->bank;
    pb->pal = e->tile;
    pb->unk4 = e->unk22;
    pb->x0 = e->x;
    pb->y0 = e->y;
    pb->x1 = e->image->width;
    pb->y1 = e->image->height;
    pb->data = DAT_02215788[a0][0] + 0xc;
    pb->w = 0x20;
    pb->h = 0x20;
    sub_0204a3d0(pb);
    o.w4 = DAT_0220B688[e->id][0]->data;
    o.w8 = (u8 *)DAT_02200050[e->bank]() + (e->tile << 5);
    o.h14 = DAT_0220B688[e->id][0]->size;
    sub_02049f5c(&o);
}

/* 0x021FBB4C */
void func_ov01_021FBB4C(u32 id)
{
    if (id >= 0x10) {
        return;
    }
    {
        Window *win = &DAT_02209888[id];

        if (win->flags & 1) {
            LayerParam021FBB4C p;

            p.layer = 0;
            p.unk2 = 0;
            p.unk4 = 0;
            p.x = win->x + (DAT_02207540 ? 0 : DAT_02207544);
            p.y = win->y + (DAT_02207540 ? 0 : DAT_02207542);
            p.unkA = 0;
            p.unkC = 0;
            p.width = win->image->width;
            p.height = win->image->height;
            p.data = NULL;
            p.cols = 0x20;
            p.rows = 0x20;
            sub_0204a3a4(&p);
            sub_0201a154(win, 0, 0xf0);
        }
    }
    sub_02002860(0x4000050, 1, 0x3e, 0x10, 0);
}

/* 0x021FBC38 */
void func_ov01_021FBC38(u32 param_1)
{
    Window *puVar1;
    Ov01WBuf38 buf;
    MapCell *p2;

    if (param_1 >= 0x10) {
        return;
    }
    puVar1 = &DAT_0220A788[param_1];
    if ((puVar1->flags & 1) != 0) {
        buf.h6 = puVar1->x;
        buf.h8 = puVar1->y;
        buf.b0 = 0;
        buf.h2 = 0;
        buf.h4 = 0;
        buf.ha = 0;
        buf.hc = 0;
        p2 = puVar1->image;
        buf.he = p2->width;
        buf.h10 = p2->height;
        buf.w14 = 0;
        buf.h18 = 0x20;
        buf.h1a = 0x20;
        sub_0204a3d0(&buf);
        sub_0201a154(puVar1, 0, 0xf0);
    }
    sub_02002860(0x4001050, 1, 0x3e, 0x10, 0);
}

/* 0x021FBCF4 */
void func_ov01_021FBCF4(u32 idx)
{
    if (idx < 0x10) {
        Window *w = &DAT_02209888[idx];
        u32 v = w->flags;
        if (v & 1) {
            w->flags = v | 0x10000000;
        }
    }
}

/* 0x021FBD20 */
void func_ov01_021FBD20(u32 idx)
{
    if (idx < 0x10) {
        Window *w = &DAT_0220A788[idx];
        u32 v = w->flags;
        if (v & 1) {
            w->flags = v | 0x10000000;
        }
    }
}

/* 0x021FBD4C */
void func_ov01_021FBD4C(void)
{
    s32 i;
    for (i = 0; i < 0x10; i++) {
        func_ov01_021FBB4C(i);
    }
}

/* 0x021FBD6C */
void func_ov01_021FBD6C(void)
{
    s32 i;
    for (i = 0; i < 0x10; i++) {
        func_ov01_021FBC38(i);
    }
}

/* 0x021FBD8C */
void func_ov01_021FBD8C(void)
{
    func_ov01_021FBD4C();
    sub_0207d850(6);
}

/* 0x021FBDA0 */
void func_ov01_021FBDA0(void)
{
    func_ov01_021FBD6C();
    sub_0207d850(6);
}

/* 0x021FBDB4 */
void *func_ov01_021FBDB4(Window *p)
{
    u32 idx;
    u32 acc;
    u8 *base;
    s32 limit;
    limit = p->timer;
    base = p->keys;
    idx = 0;
    acc = 0;
    for (;;) {
        u32 v = *(u16 *)(base + idx * 8);
        if (v == 0xFFFF) {
            return 0;
        }
        acc = (u16)(acc + v);
        if (limit <= (s32)acc) {
            return base + idx * 8;
        }
        idx = (u16)(idx + 1);
    }
}

/* 0x021FBE10 */
void func_ov01_021FBE10(void)
{
    s32 i;
    u8 *vram;
    Key021FBE10 *key;
    LoadParam021FBE10 load = { 0 };

    for (i = 0; i < 16; i++) {
        if (!(DAT_02209888[i].flags & 1)) {
            continue;
        }
        if (DAT_02209888[i].flags & 0x10000000) {
            func_ov01_021FBB4C(DAT_02209888[i].slot);
            continue;
        }
        vram = DAT_02200070[DAT_02209888[i].bank]();
        DAT_02209888[i].timer++;
        key = func_ov01_021FBDB4(&DAT_02209888[i]);
        if (key == NULL) {
            DAT_02209888[i].key++;
            DAT_02209888[i].timer = 0;
            key = func_ov01_021FBDB4(&DAT_02209888[i]);
            if (DAT_02209888[i].last != 0xFFFF && DAT_02209888[i].last == DAT_02209888[i].key) {
                func_ov01_021FBCF4(DAT_02209888[i].slot);
                continue;
            }
        }
        DAT_02209888[i].frame = key->frame;
        if (DAT_02209888[i].frame != DAT_02209888[i].shown) {
            sub_02002860(0x4000050, 1, 0x3e, key->blendA, key->blendB);
            switch (DAT_02209888[i].image->kind) {
            case 0: {
                LayerParam021FBE10 p;

                p.layer = 0;
                p.unk2 = DAT_02209888[i].tile;
                p.unk4 = DAT_02209888[i].unk22;
                p.x = DAT_02209888[i].x + (DAT_02207540 ? 0 : DAT_02207544);
                p.y = DAT_02209888[i].y + (DAT_02207540 ? 0 : DAT_02207542);
                p.unkA = 0;
                p.unkC = 0;
                p.width = DAT_02209888[i].image->width;
                p.height = DAT_02209888[i].image->height;
                p.data = DAT_02209888[i].screens[DAT_02209888[i].frame] + 0xc;
                p.cols = 0x20;
                p.rows = 0x20;
                sub_0204a3a4(&p);
                break;
            }
            case 1:
                load.src = DAT_02209888[i].bitmaps[DAT_02209888[i].frame]->data;
                load.dst = vram + DAT_02209888[i].tile * 32;
                load.size = DAT_02209888[i].bitmaps[DAT_02209888[i].frame]->size;
                sub_02049f5c(&load);
                break;
            }
        }
        DAT_02209888[i].shown = DAT_02209888[i].frame;
    }
}

/* 0x021FC024 */
void func_ov01_021FC024(void)
{
    s32 iVar5;
    Key021FBE10 *r2;
    u8 *iVar3;
    Window *puVar6;
    MapCell *q;
    Bitmap021FBE10 *e;
    Ov01WBuf24 b24;
    Ov01WBuf38 buf;

    iVar5 = 0;
    __builtin__clear(&b24, sizeof(b24));
    puVar6 = DAT_0220A788;
    do {
        if ((puVar6->flags & 1) != 0) {
            if ((puVar6->flags & 0x10000000) != 0) {
                func_ov01_021FBC38(puVar6->slot);
            } else {
                iVar3 = DAT_02200040[puVar6->bank]();
                puVar6->timer = puVar6->timer + 1;
                r2 = func_ov01_021FBDB4(puVar6);
                if (r2 == 0) {
                    puVar6->key = puVar6->key + 1;
                    puVar6->timer = 0;
                    r2 = func_ov01_021FBDB4(puVar6);
                    if (puVar6->last != 0xFFFF && puVar6->last == puVar6->key) {
                        func_ov01_021FBD20(puVar6->slot);
                        goto next;
                    }
                }
                puVar6->frame = r2->frame;
                if (puVar6->frame != puVar6->shown) {
                    sub_02002860(0x4001050, 1, 0x3e, r2->blendA, r2->blendB);
                    q = puVar6->image;
                    switch (q->kind) {
                    case 0:
                        buf.h2 = puVar6->tile;
                        buf.h4 = puVar6->unk22;
                        buf.b0 = 0;
                        buf.h6 = puVar6->x;
                        buf.h8 = puVar6->y;
                        buf.ha = 0;
                        buf.hc = 0;
                        buf.he = q->width;
                        buf.h10 = q->height;
                        buf.w14 = puVar6->screens[puVar6->frame] + 0xc;
                        buf.h18 = 0x20;
                        buf.h1a = 0x20;
                        sub_0204a3d0(&buf);
                        break;
                    case 1:
                        e = puVar6->bitmaps[puVar6->frame];
                        b24.w4 = e->data;
                        b24.w8 = iVar3 + puVar6->tile * 32;
                        b24.h14 = e->size;
                        sub_02049f5c(&b24);
                        break;
                    }
                }
                puVar6->shown = puVar6->frame;
            }
        }
    next:
        iVar5 = iVar5 + 1;
        puVar6 = puVar6 + 1;
    } while (iVar5 < 16);
}

/* 0x021FC204 */
u8 func_ov01_021FC204(s32 idx)
{
    if (idx == 0x10) {
        return 1;
    }
    return (DAT_02209888[idx].flags & 1) == 0;
}

/* 0x021FC238 */
u8 func_ov01_021FC238(s32 idx)
{
    if (idx == 0x10) {
        return 1;
    }
    return (DAT_0220A788[idx].flags & 1) == 0;
}

/* 0x021FC26C */
void func_ov01_021FC26C(s16 a, s16 b)
{
    DAT_02207544 = a;
    DAT_02207542 = b;
}

/* 0x021FC280 */
void func_ov01_021FC280(void)
{
    DAT_02207540 = 0;
}

/* 0x021FC294 */
void func_ov01_021FC294(void)
{
    DAT_02207540 = 1;
}
