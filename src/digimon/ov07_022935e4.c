/* ov07_022935e4, 73 functions 0x022935E4-0x0229AD08: the Digimon status menu of overlay 7 (GUESS: name from the
 * file map). One menu task (Ov07Menu) with one graphics block (Ov07MenuData) and nine list cursors (Ov07List).
 * No extra compiler flag. (With -ipa file the tables of one size need another order of definition; nothing in this
 * file proves the flag.) */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/ov02.h"
#include "shared/ov07.h"

/* One of the menu's nine list cursors. */
typedef struct Ov07List {
    s16 count;   /* 0x00 */
    s16 top;     /* 0x02 */
    s16 prevTop; /* 0x04 */
    s16 topMax;  /* 0x06 */
    s16 row;     /* 0x08 */
    s16 unkA;
    s16 visible; /* 0x0C */
} Ov07List;

/* Entry returned by 02032BA4 (only the fields this file reads). */
typedef struct Ov07Species {
    u8 unk0[0x2c];
    u8 unk2C;
    u8 unk2D;
    u16 unk2E;
    u8 unk30[0x3d - 0x30];
    u8 unk3D;
} Ov07Species;

typedef struct Ov07Slot {
    u8 unk0[0x12];
    s16 unk12;
    s16 unk14;
    u8 unk16[0x28 - 0x16];
} Ov07Slot;

typedef struct Ov07Chars {
    u8 unk0[0x10];
    u32 size;
    void *data;
} Ov07Chars;

typedef struct Ov07Palette {
    u8 unk0[0xc];
    void *raw;
} Ov07Palette;

typedef struct Ov07Screen {
    u8 unk0[0xc];
    u16 data[1];
} Ov07Screen;

/* DWDS struct BgGraphics */
typedef struct Ov07BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    Ov07Palette *palette;
    Ov07Chars *chars;
    Ov07Screen *screen;
} Ov07BgGraphics;

typedef struct Ov07MenuData {
    Ov07BgGraphics gfx[4]; /* 0x000 */
    u8 unk60[0x1c4 - 0x60];
    DigimonData *mon;          /* 0x1C4 */
    Ov07Slot slot1C8;
    Ov07Slot slot1F0;
    Ov07Slot rows[6];      /* 0x218 */
    s32 sprite308;
    s32 sprite30C;
    s32 sprite310;
    s32 barSprite;         /* 0x314 */
    u8 unk318[0x320 - 0x318];
    s32 sprite320;
    s32 sprites[5];        /* 0x324 */
    u8 unk338[0x33c - 0x338];
    s32 sprite33C;
    s32 sprite340;
    s32 sprite344;
    s32 sprite348;
    s32 sprite34C;
    s16 unk350;
    u8 unk352[2];
    ItemSlot *last;        /* 0x354 */
    s16 ids[0x84];         /* 0x358 */
    u16 *names[0x100];     /* 0x460 */
    ItemSlot *items[0x83]; /* 0x860 */
    s32 icons[6];          /* 0xA6C */
} Ov07MenuData;

typedef struct Ov07Menu {
    u8 unk0[0x10];
    void (*end)(void);     /* 0x10 */
    u8 unk14[8];
    u16 state;             /* 0x1C */
    u8 unk1E[2];
    SaveData *save;        /* 0x20 */
    Ov07MenuData *data;    /* 0x24 */
    Ov07List *list[9];     /* 0x28 */
    s32 handle4C[6];
    s32 handle64;
    s32 handle68;
    s32 handle6C[4];
    s16 counter;           /* 0x7C */
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    s32 unk88;
    s32 unk8C;
    s16 unk90;
    u8 unk92[2];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
} Ov07Menu;

typedef struct Ov07TaskRef {
    s32 id;
    Ov07Menu *menu;
} Ov07TaskRef;

/* Task made by 0202A7C4 as used by the party cursor (02296F6C). */
typedef struct Ov07Cursor {
    u8 unk0[0x50];
    s32 unk50;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    s8 unk59;
    s8 unk5A;
} Ov07Cursor;

/* The same kind of task as used by the five-button ring (02297C24). */
typedef struct Ov07Ring {
    u8 unk0[0x50];
    u8 unk50;
    u8 unk51;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58[0x5c - 0x58];
    u8 unk5C;
} Ov07Ring;

typedef struct Ov07Button {
    u8 unk0[0x26];
    s16 unk26;
    s16 unk28;
} Ov07Button;

typedef struct Ov07Sprite {
    u16 unk0;
    s16 x; /* 0x02 */
    u16 unk4;
    s16 y; /* 0x06 */
} Ov07Sprite;

typedef struct Ov07Pos {
    u16 unk0;
    s16 x;
    s16 y;
} Ov07Pos;

typedef struct Ov07Window {
    u8 unk0[0xE];
    s16 x; /* 0x0E */
    s16 y; /* 0x10 */
    s16 w; /* 0x12 */
    s16 h; /* 0x14 */
} Ov07Window;

/* DWDS struct VramCopy */
typedef struct Ov07VramCopy {
    u16 flags;
    void *src;
    void *dest;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 size;
} Ov07VramCopy;

/* DWDS struct ScreenCopy */
typedef struct Ov07ScreenCopy {
    u8 bg;
    s16 unk2;
    s16 unk4;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u16 *src;
    s16 srcWidth;
    s16 srcHeight;
} Ov07ScreenCopy;

typedef struct Ov07Req8 {
    u8 id;
    u8 pad;
    s16 b2;
    s16 b4;
    s16 b6;
} Ov07Req8;

typedef struct Ov07Req2 {
    u8 id;
    u8 v;
} Ov07Req2;

/* request of 020688C0 */
typedef struct Ov07Desc688C0 {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    DigimonData *f08;
    u16 f0c;
    u16 f0e;
    u8 pad10[2];
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
    u16 f1c;
    u16 f1e;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
} Ov07Desc688C0;

/* request of 02069768 */
typedef struct Ov07Desc69768 {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    DigimonData *f0c;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 pad18[0xa];
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2a;
    u8 f2c;
    u8 pad2d[3];
} Ov07Desc69768;

/* request of 0206C64C */
typedef struct Ov07Desc6C64C {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    DigimonData *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
    u16 f1c;
    u16 f1e;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
} Ov07Desc6C64C;

/* request of 0206B654 */
typedef struct Ov07Desc6B654 {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
} Ov07Desc6B654;

/* request of 0206E1FC */
typedef struct Ov07Desc6E1FC {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    DigimonData *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u8 pad16[2];
} Ov07Desc6E1FC;

/* request of 0206DE4C */
typedef struct Ov07Desc6DE4C {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0a;
    s32 f0c;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
} Ov07Desc6DE4C;

/* request of 0206F0DC */
typedef struct Ov07Desc6F0DC {
    u8 a;
    u8 pad;
    s16 b;
    s16 c;
    s16 pad2;
    DigimonData *d;
    s16 e, f, g, h, i, j;
} Ov07Desc6F0DC;

/* request of 0206E700 */
typedef struct Ov07Desc6E700 {
    u8 a;
    u8 pad;
    s16 b;
    s16 c;
    s16 d;
    s16 e, f, g, h, i, j;
} Ov07Desc6E700;

typedef struct Ov07BarSetup {
    s16 pos;
    s16 page;
    s16 count;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 sprite; /* 0x10 */
    s16 ofsX;
    s16 ofsY;
} Ov07BarSetup;

typedef struct Ov07ListSetup {
    u16 **names; /* 0x00 */
    s16 *ids;   /* 0x04 */
    u8 unk8;
    u8 unk9;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 visible;       /* 0x10 */
    s16 count;         /* 0x12 */
    const s16 *unk14;
    s16 unk18;
    s16 unk1A;
    s16 top;           /* 0x1C */
    void *text;        /* 0x20 */
    u8 win;            /* 0x24 */
    u8 grey[8];        /* 0x25 */
} Ov07ListSetup;

/* Button rectangles (x, y, width, height), and the list's column table. */
const s16 data_022A44A8[] = { 136, 8, 32, 16, 168, 8, 32, 16, 200, 8, 32, 16 };
const s16 data_022A4490[] = { 3, 1, 3, 3, 3, 5, 3, 7, 3, 9, 3, 11 };
const s16 data_022A44C0[] = { 136, 40, 120, 16, 136, 56, 120, 16, 136, 72, 120, 16 };
const s16 data_022A44D8[] = { 1, 6, 7, 6, 13, 6, 19, 6, 25, 6, 13, 12, 19, 12, 25, 12 };
const s16 data_022A44F8[] = { 144, 40, 120, 16, 144, 56, 120, 16, 144, 72, 120, 16, 144, 88, 120, 16,
                              144, 120, 120, 16 };
const s16 data_022A4520[] = { 176, 8, 40, 40, 208, 30, 40, 40, 196, 64, 40, 40, 156, 64, 40, 40, 144, 30, 40, 40 };
const s16 data_022A4578[] = { 16, 32, 224, 16, 16, 48, 224, 16, 16, 64, 224, 16, 16, 80, 224, 16,
                              -983, 96, 224, 16, 16, 112, 224, 16 };
const s16 data_022A4548[] = { 136, 32, 96, 16, 136, 48, 96, 16, 136, 64, 96, 16, 136, 80, 96, 16,
                              136, 96, 96, 16, 136, 112, 96, 16 };
const s16 data_022A45A8[] = { 8, 64, 48, 48, 56, 64, 48, 48, 104, 64, 48, 48, 152, 64, 48, 48,
                              200, 64, 48, 48, 104, 112, 48, 48, 152, 112, 48, 48, 200, 112, 48, 48 };
s16 data_022A4760[] = { 128, 80, 64, 32, 64, 80, 64, 32, 0, 0, 0, 0, 0, 0, 0, 0 };
Ov07TaskRef data_022A4828;

s32 func_ov07_022935E4(s32 x, s32 y, s32 w, s32 h);
void func_ov07_0229364C(Ov07Menu *o);
void func_ov07_02293F68(void);
void func_ov07_0229420C(void);
void func_ov07_02295CBC(Ov07Menu *o);
void func_ov07_02295E18(Ov07Menu *o);
void func_ov07_022960A8(Ov07Menu *o);
void func_ov07_022963A4(void);
void func_ov07_0229644C(void);
void func_ov07_02296504(void);
void func_ov07_02296564(Ov07Menu *o);
void func_ov07_022965E8(void);
void func_ov07_02296600(Ov07Menu *o);
void func_ov07_02296690(void);
void func_ov07_022966C4(void);
void func_ov07_022966DC(Ov07Menu *o);
void func_ov07_02296774(void);
void func_ov07_0229678C(Ov07Menu *o);
void func_ov07_0229693C(void);
void func_ov07_02296974(s16 a0, u8 a1, s32 a2, s16 a3, u16 a4, s32 a5, u16 a6);
void func_ov07_02296A20(Ov07Menu *o);
void func_ov07_02296BA0(void);
void func_ov07_02296BD8(Ov07Menu *o);
void func_ov07_02296C3C(Ov07Menu *o);
void func_ov07_02296C54(Ov07Menu *o);
void func_ov07_02296C6C(Ov07Menu *o);
void func_ov07_02296DB0(void);
void func_ov07_02296DE8(Ov07Menu *o);
void func_ov07_02296EE4(Ov07Menu *o);
void func_ov07_02296F6C(s32 sel, s32 unused, Ov07Cursor *ctx);
void func_ov07_022978F0(Ov07Menu *o);
void func_ov07_02297B98(Ov07Menu *o);
void func_ov07_02297BC0(Ov07Menu *o);
u8 func_ov07_02297C08(Ov07Menu *o);
void func_ov07_02297C24(s32 a0, s32 a1, Ov07Ring *o);
void func_ov07_02298914(Ov07Menu *o);
void func_ov07_022989F8(Ov07Menu *o);
void func_ov07_02298A38(s32 a, s32 b, Ov07Button *c);
void func_ov07_02298D0C(Ov07Menu *o);
void func_ov07_02298DF0(Ov07Menu *o);
void func_ov07_02298E34(s32 a, s32 b, void *c);
void func_ov07_02298FB0(Ov07Menu *o);
void func_ov07_0229913C(Ov07Menu *o);
void func_ov07_02299174(Ov07Menu *o);
void func_ov07_02299184(Ov07Menu *o);
void func_ov07_02299194(s32 a, s32 b, void *c);
void func_ov07_022993BC(Ov07Menu *o);
void func_ov07_022994A4(Ov07Menu *o);
void func_ov07_022994D8(s32 a, s32 b, void *c);
void func_ov07_02299774(Ov07Menu *o);
void func_ov07_02299830(Ov07Menu *o);
void func_ov07_02299864(Ov07Menu *o);
void func_ov07_02299874(s32 a, s32 b, void *c);
void func_ov07_02299984(Ov07Menu *o);
void func_ov07_02299DF4(Ov07Menu *o);
void func_ov07_02299EDC(Ov07Menu *o);
void func_ov07_02299EEC(Ov07Menu *o);
void func_ov07_02299EFC(s32 button, s32 unused, void *task);
void func_ov07_0229A39C(Ov07Menu *o);
void func_ov07_0229A54C(Ov07Menu *o);
void func_ov07_0229A580(s32 a, s32 b, void *c);
void func_ov07_0229A780(Ov07Menu *o);
void func_ov07_0229A83C(Ov07Menu *o);
void func_ov07_0229A870(s32 a, s32 b, void *c);
void func_ov07_0229A94C(void);
void func_ov07_0229A9F4(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f);
void func_ov07_0229AB80(Ov07Menu *o);
void func_ov07_0229AC84(void);
void func_ov07_0229ACB0(void);
void func_ov07_0229ACDC(void);

static inline void *Alloc(u32 size)
{
    void *p = sub_020c6d68(g_0218EA0C, size, 4);

    if (p) {
        sub_020807b4();
    }
    if (sub_0202a5f4()) {
        u32 used = sub_020807f4();

        g_0218EA10 = (used > g_0218EA10) ? used : g_0218EA10;
    }
    return p;
}

/* 0x022935E4 */
s32 func_ov07_022935E4(s32 x, s32 y, s32 w, s32 h)
{
    s32 p;
    s16 a;
    s16 b;

    p = sub_0208117c();
    if (p == 0) {
        return 0;
    }
    a = sub_0208118c();
    b = sub_0208119c();
    if (x <= a && x + w >= a && y <= b && y + h >= b) {
        return 1;
    }
    return 0;
}

/* 0x0229364C */
void func_ov07_0229364C(Ov07Menu *o)
{
    s32 i;

    func_ov07_022965E8();
    func_ov07_022966C4();
    func_ov07_02296774();
    func_ov07_02296EE4(o);
    func_ov07_02297BC0(o);
    func_ov02_022292BC();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    if (o->data->slot1C8.unk12 != 0 && o->data->slot1C8.unk14 != 0) {
        sub_02051bc4(&o->data->slot1C8);
        sub_0201a154(&o->data->slot1C8, 0, 0x28);
    }
    if (o->data->slot1F0.unk12 != 0 && o->data->slot1F0.unk14 != 0) {
        sub_02051bc4(&o->data->slot1F0);
        sub_0201a154(&o->data->slot1F0, 0, 0x28);
    }
    for (i = 0; i < 6; i++) {
        if (o->data->rows[i].unk12 != 0 && o->data->rows[i].unk14 != 0) {
            sub_02051bc4(&o->data->rows[i]);
            sub_0201a154(&o->data->rows[i], 0, 0x28);
        }
    }
    sub_0207ac0c();
    sub_0207ac30();
    func_ov07_02295E18(o);
    func_ov07_022963A4();
    func_ov07_02296504();
    if (o->unk7E != 0xff) {
        sub_0204f99c(o->unk7E);
        o->unk7E = 0xff;
    }
    if (o->unk7F != 0xff) {
        sub_0204f99c(o->unk7F);
        o->unk7F = 0xff;
    }
    if (o->unk80 != 0xff) {
        sub_0204f99c(o->unk80);
        o->unk80 = 0xff;
    }
    if (o->unk81 != 0xff) {
        sub_0204f99c(o->unk81);
        o->unk81 = 0xff;
    }
    if (o->unk82 != 0xff) {
        sub_0204f99c(o->unk82);
        o->unk82 = 0xff;
    }
    if (o->unk83 != 0xff) {
        sub_0204f99c(o->unk83);
        o->unk83 = 0xff;
    }
    if (o->unk84 != 0xff) {
        sub_0204f99c(o->unk84);
        o->unk84 = 0xff;
    }
    sub_02068770();
    sub_020687a0();
}

/* 0x02293828 */
u8 func_ov07_02293828(void)
{
    return data_022A4828.menu == 0;
}

/* 0x02293848 */
void func_ov07_02293848(void)
{
    Ov07Menu *work;
    Ov07MenuData *gfx;
    Ov07List *p;
    s32 i;

    sub_02054fa4();
    sub_0202a610(0);
    sub_0202a610(2);
    sub_0202eb88(9);
    work = sub_02082320(func_ov07_0229420C, 0x11d);
    data_022A4828.id = sub_020824b8(work);
    data_022A4828.menu = work;
    work->end = func_ov07_0229409C;
    work->save = &g_021357C8;

    gfx = Alloc(sizeof(Ov07MenuData));
    work->data = gfx;
    sub_0201a154(gfx, 0, sizeof(Ov07MenuData));
    for (i = 0; i < 6; i++) {
        work->data->icons[i] = -1;
    }

    p = Alloc(sizeof(Ov07List));
    work->list[0] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[1] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[2] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[3] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[4] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[5] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[6] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[7] = p;
    __builtin__clear(p, sizeof(Ov07List));
    p = Alloc(sizeof(Ov07List));
    work->list[8] = p;
    __builtin__clear(p, sizeof(Ov07List));

    sub_021fc63c(0x100, -1);
    sub_021fc63c(-1, 0x100);
    work->state = 0;
    /* rs2 draft b: the handles one by one (no copy of the -1 may become ready with it, else it is issued before the
       zero store of state); the two zero bytes 0x85/0x86 chained instead */
    work->handle4C[0] = -1;
    work->handle4C[1] = -1;
    work->handle4C[2] = -1;
    work->handle4C[3] = -1;
    work->handle4C[4] = -1;
    work->handle4C[5] = -1;
    work->handle6C[0] = -1;
    work->handle6C[1] = -1;
    work->handle6C[2] = -1;
    work->handle6C[3] = -1;
    work->unk7E = 0xff;
    work->unk7F = 0xff;
    work->unk80 = 0xff;
    work->unk81 = 0xff;
    work->unk82 = 0xff;
    work->unk83 = 0xff;
    work->unk84 = 0xff;
    work->unk86 = work->unk85 = 0;
    work->unk94 = -1;
    work->unk98 = -1;
    work->unk9C = -1;
    func_ov07_02295CBC(work);
    func_ov07_022960A8(work);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_ov07_0229644C();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    work->unk7E = sub_020687d0(0xa, 1, 0, 0);
    work->data->sprite30C = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    work->data->sprite308 = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
    sub_0207c034(work->data->sprite308, 1, -1);
    work->data->sprite310 = sub_0207a944(0x17d, 0xa4, 0xb0, 0xe, 0);
    func_ov02_022292B0();
    func_ov02_02229298();
}

/* 0x02293F68 */
void func_ov07_02293F68(void)
{
    Ov07Menu *o;

    sub_0202a610(2);
    sub_0202eb88(9);
    sub_021fc63c(0x100, -1);
    sub_021fc63c(-1, 0x100);
    o = sub_02082478(data_022A4828.id);
    func_ov07_02295CBC(o);
    func_ov07_022960A8(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_ov07_0229644C();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    o->unk7E = sub_020687d0(10, 1, 0, 0);
    o->data->sprite30C = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    o->data->sprite308 = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
    sub_0207c034(o->data->sprite308, 1, -1);
    o->data->sprite310 = sub_0207a944(0x17d, 0xa4, 0xb0, 0xe, 0);
    func_ov02_022292B0();
    func_ov02_02229298();
}

#define FREE_AT(ptr) do { \
    h = (ptr); \
    if (h != 0) sub_020807cc(); \
    sub_020c6d28(g_0218EA0C, h); \
} while (0)
/* 0x0229409C */
void func_ov07_0229409C(void)
{
    Ov07Menu *p;
    void *h;
    p = sub_0208245c();
    FREE_AT(p->data);
    FREE_AT(p->list[0]);
    FREE_AT(p->list[1]);
    FREE_AT(p->list[2]);
    FREE_AT(p->list[3]);
    FREE_AT(p->list[4]);
    FREE_AT(p->list[5]);
    FREE_AT(p->list[6]);
    FREE_AT(p->list[7]);
    h = p->list[8];
    if (h != 0) sub_020807cc();
    sub_020c6d28(g_0218EA0C, h);
    data_022A4828.id = -1;
    data_022A4828.menu = 0;
    sub_0203d3dc();
}

/* 0x0229420C */
void func_ov07_0229420C(void)
{
    Ov07Menu *o;
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    o = sub_0208245c();
    sub_020807f4();
    sub_020807e4();
    switch (o->state) {
    case 0:
        o->unk80 = sub_020687d0(0, 1, -0x10, 8);
        func_ov07_02296600(o);
        sub_0207a6a4(0x17d, 0xa4, 0xb0, 0xe, 0, o->data->sprite310);
        o->state++;
        break;
    case 1: {
        Ov07Req8 s;
        s.id = o->unk80; s.b2 = 1; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        o->state++;
        break;
    }
    case 2:
        if (sub_02067db4(o->unk80) == 0) {
            break;
        }
        o->state++;
        break;
    case 3:
        sub_02073c64(0x100, 0, 0xb);
        sub_020672a4(0x15, &o->data->slot1C8, 2, 0, 2, 1);
        o->state++;
        o->counter = 0;
        break;
    case 4:
        func_ov02_022292A4();
        func_ov02_0222928C();
        if (o->counter++ < 8) {
            break;
        }
        sub_020741e0(0, 0);
        func_ov07_02296DE8(o);
        sub_0207c034(o->data->sprite308, 1, -1);
        o->state = 0xa;
        o->counter = 0;
        break;
    case 0xa:
        func_ov02_022292A4();
        func_ov02_0222928C();
        break;
    case 0x3f2: {
        Ov07Req2 t;
        sub_02074040();
        func_ov07_022966C4();
        sub_020677e0();
        func_ov07_02296EE4(o);
        t.id = o->unk80; t.v = 2;
        sub_02067fa8(&t);
        o->state++;
        break;
    }
    case 0x3f3:
        if (sub_02068024(o->unk80) == 0) {
            break;
        }
        o->state++;
        break;
    case 0x3f4:
        if (o->unk80 != 0xff) {
            sub_0204f99c(o->unk80);
            o->unk80 = 0xff;
        }
        sub_021fd070(0);
        sub_021fd070(0x40);
        o->state++;
        break;
    case 0x3f5:
        o->state = 0x64;
        break;
    case 0x2332:
        sub_02074040();
        func_ov07_02296EE4(o);
        func_ov07_022966C4();
        sub_021fd070(0);
        sub_021fd070(0x40);
        o->state = 0x384;
        break;
    case 0x64:
        func_ov07_022978F0(o);
        o->unk7F = sub_020687d0(2, 1, -0x10, 8);
        o->unk82 = sub_020687d0(0, 0, -0x1f, 4);
        o->unk84 = sub_020687d0(0xb, 0, 0x20, 0xe);
        sub_0207a6a4(0x17d, 0xa4, 0xb0, 0xe, 0, o->data->sprite310);
        func_ov07_02296564(o);
        func_ov07_022966DC(o);
        func_ov07_0229AC84();
        o->state++;
        break;
    case 0x65: {
        Ov07Req8 s;
        s.id = o->unk7F; s.b2 = 1; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk82; s.b2 = 1; s.b4 = 4; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk84; s.b2 = 0x11; s.b4 = 0xe; s.b6 = 1;
        sub_02067cc0(&s);
        o->state++;
        break;
    }
    case 0x66:
        a = sub_02067db4(o->unk7F);
        b = sub_02067db4(o->unk82);
        c = sub_02067db4(o->unk84);
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        o->counter = 0;
        break;
    case 0x67:
        if (o->counter++ < 8) {
            break;
        }
        sub_020672a4(0x16, &o->data->slot1C8, 2, 0, 2, 1);
        sub_0207c034(o->data->sprite308, 1, -1);
        o->state = 0x6e;
        o->counter = 0;
        break;
    case 0x456: {
        Ov07Req2 t;
        sub_020677e0();
        func_ov07_022965E8();
        func_ov07_02296774();
        t.id = o->unk7F; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk82; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk84; t.v = 2;
        sub_02067fa8(&t);
        func_ov07_02297B98(o);
        o->state++;
        break;
    }
    case 0x457:
        a = sub_02068024(o->unk7F);
        b = sub_02068024(o->unk82);
        c = sub_02068024(o->unk84);
        d = func_ov07_02297C08(o);
        if (a == 0 || b == 0 || c == 0 || d == 0) {
            break;
        }
        o->state++;
        break;
    case 0x458:
        if (o->unk7F != 0xff) {
            sub_0204f99c(o->unk7F);
            o->unk7F = 0xff;
        }
        if (o->unk82 != 0xff) {
            sub_0204f99c(o->unk82);
            o->unk82 = 0xff;
        }
        if (o->unk84 != 0xff) {
            sub_0204f99c(o->unk84);
            o->unk84 = 0xff;
        }
        o->state++;
        break;
    case 0x459:
        sub_0203d3dc();
        switch (o->list[1]->row) {
        case 0:
            sub_0207c034(o->data->sprite308, 2, -1);
            o->state = 0xc8;
            break;
        case 1:
            sub_0207c034(o->data->sprite308, 2, -1);
            o->state = 0xd2;
            break;
        case 2:
            o->state = 0xdc;
            break;
        case 3:
            o->state = 0xe6;
            break;
        case 4:
            o->state = 0xf0;
            break;
        }
        break;
    case 0x2396: {
        Ov07Req2 t;
        func_ov07_022965E8();
        func_ov07_02296774();
        t.id = o->unk7F; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk82; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk84; t.v = 2;
        sub_02067fa8(&t);
        func_ov07_02297B98(o);
        o->list[1]->row = 0;
        sub_0203d3dc();
        o->state++;
        break;
    }
    case 0x2397:
        a = sub_02068024(o->unk7F);
        b = sub_02068024(o->unk82);
        c = sub_02068024(o->unk84);
        d = func_ov07_02297C08(o);
        if (a == 0 || b == 0 || c == 0 || d == 0) {
            break;
        }
        o->state++;
        break;
    case 0x2398:
        if (o->unk7F != 0xff) {
            sub_0204f99c(o->unk7F);
            o->unk7F = 0xff;
        }
        if (o->unk82 != 0xff) {
            sub_0204f99c(o->unk82);
            o->unk82 = 0xff;
        }
        if (o->unk84 != 0xff) {
            sub_0204f99c(o->unk84);
            o->unk84 = 0xff;
        }
        sub_021fd070(0);
        sub_021fd070(0x40);
        o->state++;
        break;
    case 0xc8:
        o->unk7F = sub_020687d0(0, 1, -0x11, 7);
        o->unk81 = sub_020687d0(4, 0, -0x20, 3);
        o->unk80 = sub_020687d0(1, 1, 0x20, 7);
        sub_020672a4(0xd, &o->data->slot1C8, 2, 0, 2, 1);
        func_ov07_0229678C(o);
        sub_0207a6a4(0x183, 0xa4, 0xb0, 0xe, 0, o->data->sprite310);
        func_ov07_0229ACB0();
        o->state++;
        break;
    case 0xc9: {
        Ov07Req8 s;
        s.id = o->unk7F; s.b2 = 1; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk81; s.b2 = 2; s.b4 = 3; s.b6 = 2;
        sub_02067cc0(&s);
        s.id = o->unk80; s.b2 = 0x10; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        o->state++;
    }
    case 0xca:
        a = sub_02067db4(o->unk7F);
        b = sub_02067db4(o->unk81);
        c = sub_02067db4(o->unk80);
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0xcb:
        func_ov07_02298914(o);
        o->state = 0xcd;
        break;
    case 0x23f0: {
        Ov07Req2 t;
        func_ov07_022989F8(o);
        t.id = o->unk7F; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk81; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk80; t.v = 2;
        sub_02067fa8(&t);
        func_ov07_0229693C();
        o->state++;
        break;
    }
    case 0x23f1:
        a = sub_02068024(o->unk7F);
        b = sub_02068024(o->unk81);
        c = sub_02068024(o->unk80);
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0x23f2:
        if (o->unk7F != 0xff) {
            sub_0204f99c(o->unk7F);
            o->unk7F = 0xff;
        }
        if (o->unk81 != 0xff) {
            sub_0204f99c(o->unk81);
            o->unk81 = 0xff;
        }
        if (o->unk80 != 0xff) {
            sub_0204f99c(o->unk80);
            o->unk80 = 0xff;
        }
        func_ov07_0229ACDC();
        o->state = 0x64;
        sub_0203d3dc();
        break;
    case 0xd2:
        o->unk7F = sub_020687d0(0, 1, -0x11, 7);
        o->unk81 = sub_020687d0(0x10, 0, -0x11, 2);
        o->unk82 = sub_020687d0(8, 0, 0x20, 4);
        o->unk83 = sub_020687d0(0xe, 0, 0x20, 0xf);
        sub_020672a4(0xe, &o->data->slot1C8, 2, 0, 2, 1);
        func_ov07_02296A20(o);
        sub_0207a6a4(0x182, 0xa4, 0xb0, 0xe, 0, o->data->sprite310);
        o->state++;
        break;
    case 0xd3: {
        Ov07Req8 s;
        s.id = o->unk7F; s.b2 = 1; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk81; s.b2 = 1; s.b4 = 2; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk82; s.b2 = 0x10; s.b4 = 4; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk83; s.b2 = 0x10; s.b4 = 0xf; s.b6 = 1;
        sub_02067cc0(&s);
        o->state++;
        break;
    }
    case 0xd4:
        a = sub_02067db4(o->unk7F);
        b = sub_02067db4(o->unk81);
        c = sub_02067db4(o->unk82);
        d = sub_02067db4(o->unk83);
        if (a == 0 || b == 0 || c == 0 || d == 0) {
            break;
        }
        o->state++;
        break;
    case 0xd5:
        func_ov07_02298D0C(o);
        o->state = 0xd7;
        break;
    case 0x23fa: {
        Ov07Req2 t;
        func_ov07_02298DF0(o);
        t.id = o->unk7F; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk81; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk82; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk83; t.v = 2;
        sub_02067fa8(&t);
        func_ov07_02296BA0();
        o->state++;
        break;
    }
    case 0x23fb:
        a = sub_02068024(o->unk7F);
        b = sub_02068024(o->unk81);
        c = sub_02068024(o->unk82);
        d = sub_02068024(o->unk83);
        if (a == 0 || b == 0 || c == 0 || d == 0) {
            break;
        }
        o->state++;
        break;
    case 0x23fc:
        if (o->unk7F != 0xff) {
            sub_0204f99c(o->unk7F);
            o->unk7F = 0xff;
        }
        if (o->unk81 != 0xff) {
            sub_0204f99c(o->unk81);
            o->unk81 = 0xff;
        }
        if (o->unk82 != 0xff) {
            sub_0204f99c(o->unk82);
            o->unk82 = 0xff;
        }
        if (o->unk83 != 0xff) {
            sub_0204f99c(o->unk83);
            o->unk83 = 0xff;
        }
        o->state = 0x64;
        sub_0203d3dc();
        break;
    case 0xdc:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 0xdd:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        func_ov07_0229364C(o);
        o->state++;
        return;
    case 0xde:
        sub_0204d87c(o->data->mon);
        o->state++;
        return;
    case 0xdf:
        if (sub_0204e354() == 0) {
            o->state++;
        }
        return;
    case 0xe0:
        func_ov07_02293F68();
        o->state++;
        return;
    case 0xe1:
        func_ov07_0229AC84();
        o->state = 0x64;
        sub_0203d3dc();
        break;
    case 0xe6:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 0xe7:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        func_ov07_0229364C(o);
        o->state++;
        return;
    case 0xe8:
        func_ov07_02288AF4(o->data->mon);
        o->state++;
        return;
    case 0xe9:
        if (func_ov07_02289340() == 1) {
            o->state++;
        }
        return;
    case 0xea:
        func_ov07_02293F68();
        o->state++;
        return;
    case 0xeb:
        func_ov07_0229AC84();
        o->state = 0x64;
        sub_0203d3dc();
        break;
    case 0xf0:
        o->unk7F = sub_020687d0(0, 1, -0x11, 7);
        o->unk81 = sub_020687d0(3, 0, -0x11, 2);
        o->unk82 = sub_020687d0(9, 0, 0x20, 4);
        sub_020672a4(0xf, &o->data->slot1C8, 2, 0, 2, 1);
        func_ov07_02296C6C(o);
        sub_0207a6a4(0x185, 0xa4, 0xb0, 0xe, 0, o->data->sprite310);
        o->state++;
        break;
    case 0xf1: {
        Ov07Req8 s;
        s.id = o->unk7F; s.b2 = 1; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk81; s.b2 = 1; s.b4 = 2; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->unk82; s.b2 = 0x10; s.b4 = 4; s.b6 = 1;
        sub_02067cc0(&s);
        o->state++;
        break;
    }
    case 0xf2:
        a = sub_02067db4(o->unk7F);
        b = sub_02067db4(o->unk81);
        c = sub_02067db4(o->unk82);
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0xf3:
        func_ov07_02298FB0(o);
        o->state = 0xf5;
        break;
    case 0x4dd:
        func_ov07_022993BC(o);
        o->state++;
        break;
    case 0x8c5:
        func_ov07_022994A4(o);
        func_ov07_02299184(o);
        o->state = 0x12c;
        sub_0203d3dc();
        break;
    case 0xcad:
        func_ov07_022994A4(o);
        func_ov07_02299184(o);
        o->state = 0xf5;
        sub_0203d3dc();
        break;
    case 0x1095:
        func_ov07_022994A4(o);
        func_ov07_02299184(o);
        o->state = 0xf5;
        sub_0203d3dc();
        break;
    case 0x2418: {
        Ov07Req2 t;
        func_ov07_0229913C(o);
        t.id = o->unk7F; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk81; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->unk82; t.v = 2;
        sub_02067fa8(&t);
        func_ov07_02296DB0();
        o->state++;
        break;
    }
    case 0x2419:
        a = sub_02068024(o->unk7F);
        b = sub_02068024(o->unk81);
        c = sub_02068024(o->unk82);
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0x241a:
        if (o->unk7F != 0xff) {
            sub_0204f99c(o->unk7F);
            o->unk7F = 0xff;
        }
        if (o->unk81 != 0xff) {
            sub_0204f99c(o->unk81);
            o->unk81 = 0xff;
        }
        if (o->unk82 != 0xff) {
            sub_0204f99c(o->unk82);
            o->unk82 = 0xff;
        }
        o->state = 0x64;
        sub_0203d3dc();
        break;
    case 0x12c: {
        Ov07Req2 t;
        func_ov07_0229913C(o);
        t.id = o->unk82; t.v = 2;
        sub_02067fa8(&t);
        sub_0206f5f4(0);
        sub_0206f5c8(0);
        o->state++;
        break;
    }
    case 0x12d:
        if (sub_02068024(o->unk82) == 0) {
            break;
        }
        if (o->unk82 != 0xff) {
            sub_0204f99c(o->unk82);
            o->unk82 = 0xff;
        }
        o->state++;
        break;
    case 0x12e:
        o->unk82 = sub_020687d0(7, 0, 0x20, 4);
        o->state++;
        break;
    case 0x12f: {
        Ov07Req8 s;
        s.id = o->unk82; s.b2 = 0x10; s.b4 = 4; s.b6 = 1;
        sub_02067cc0(&s);
        o->state++;
        break;
    }
    case 0x130:
        if (sub_02067db4(o->unk82) == 0) {
            break;
        }
        o->state++;
        break;
    case 0x131:
        func_ov07_02299774(o);
        o->state = 0x137;
        break;
    case 0x137:
        func_ov07_02299864(o);
        sub_020677e0();
        o->state = 0xcee;
        break;
    case 0xcee:
        func_ov07_02299984(o);
        o->state++;
        break;
    case 0xcf6:
        sub_020677e0();
        func_ov07_02299DF4(o);
        o->state = 0x245e;
        break;
    case 0xcf7:
        func_ov07_02299DF4(o);
        sub_020677e0();
        o->state = 0x245e;
        break;
    case 0x245e: {
        Ov07Req2 t;
        func_ov07_02299830(o);
        t.id = o->unk82; t.v = 2;
        sub_02067fa8(&t);
        o->state++;
        break;
    }
    case 0x245f:
        if (sub_02068024(o->unk82) == 0) {
            break;
        }
        if (o->unk82 != 0xff) {
            sub_0204f99c(o->unk82);
            o->unk82 = 0xff;
        }
        o->state++;
        break;
    case 0x2460:
        sub_0203d3dc();
        o->unk82 = sub_020687d0(9, 0, 0x20, 4);
        func_ov07_02296BD8(o);
        o->state++;
        break;
    case 0x2461: {
        Ov07Req8 s;
        s.id = o->unk82; s.b2 = 0x10; s.b4 = 4; s.b6 = 1;
        sub_02067cc0(&s);
        o->state++;
        break;
    }
    case 0x2462:
        if (sub_02067db4(o->unk82) == 0) {
            break;
        }
        o->state++;
        break;
    case 0x2463:
        func_ov07_02298FB0(o);
        o->state = 0xf5;
        break;
    case 0x140:
        func_ov07_0229A39C(o);
        o->state++;
        break;
    case 0x528:
        func_ov07_0229A54C(o);
        o->state = 0xcf6;
        break;
    case 0x910:
        func_ov07_0229A54C(o);
        func_ov07_0229A780(o);
        o->state++;
        break;
    case 0x912:
        func_ov07_02299EEC(o);
        o->state = 0xcef;
        break;
    case 0x913: {
        ItemSlot *p = o->data->items[o->list[7]->row + o->list[7]->top];
        if (p != 0) {
            sub_0205f0fc(p->id);
            func_ov07_02299DF4(o);
        }
        o->state++;
        break;
    }
    case 0x914:
        o->state = 0xcee;
        break;
    case 0xcf8:
        o->state = 0x2468;
        break;
    case 0x2468:
        func_ov07_0229A54C(o);
        func_ov07_02299EEC(o);
        o->state = 0xcef;
        break;
    case 0x384:
        func_ov07_0229364C(o);
        o->state++;
        return;
    case 0x385:
        sub_020823d8(o);
        return;
    case 0x2399:
        o->state = 0;
        break;
    case 0x6e:
    case 0xcd:
    case 0xcef:
    case 0xf5:
    case 0x136:
    case 0x141:
    case 0x4de:
    case 0x911:
        break;
    }
    func_ov07_0229AB80(o);
}

/* 0x02295CBC */
void func_ov07_02295CBC(Ov07Menu *o)
{
    char *const *s;
    s = sub_0205adf0(0x59);
    o->data->gfx[0].paletteFile = sub_02081f10(&o->data->gfx[0].palette, s[0]);
    o->data->gfx[0].charFile = sub_02081e68(&o->data->gfx[0].chars, s[1]);
    o->data->gfx[0].screenFile = sub_02081fb8(&o->data->gfx[0].screen, s[2]);
    s = sub_0205adf0(0x59);
    o->data->gfx[1].paletteFile = sub_02081f10(&o->data->gfx[1].palette, s[0]);
    o->data->gfx[1].charFile = sub_02081e68(&o->data->gfx[1].chars, s[1]);
    o->data->gfx[1].screenFile = sub_02081fb8(&o->data->gfx[1].screen, s[2]);
    s = sub_0205adf0(0x60);
    o->data->gfx[2].paletteFile = sub_02081f10(&o->data->gfx[2].palette, s[0]);
    o->data->gfx[2].charFile = sub_02081e68(&o->data->gfx[2].chars, s[1]);
    o->data->gfx[2].screenFile = sub_02081fb8(&o->data->gfx[2].screen, s[2]);
    s = sub_0205adf0(2);
    o->data->gfx[3].paletteFile = sub_02081f10(&o->data->gfx[3].palette, s[0]);
    o->data->gfx[3].charFile = sub_02081e68(&o->data->gfx[3].chars, s[1]);
    o->data->gfx[3].screenFile = sub_02081fb8(&o->data->gfx[3].screen, s[2]);
}

/* 0x02295E18 */
void func_ov07_02295E18(Ov07Menu *o)
{
    void *h;

    sub_0204d444(o->unk88);
    sub_0204d430(o->unk8C);
    h = o->data->gfx[0].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[0].paletteFile = 0;
    }
    h = o->data->gfx[0].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[0].charFile = 0;
    }
    h = o->data->gfx[0].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[0].screenFile = 0;
    }
    h = o->data->gfx[1].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[1].paletteFile = 0;
    }
    h = o->data->gfx[1].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[1].charFile = 0;
    }
    h = o->data->gfx[1].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[1].screenFile = 0;
    }
    h = o->data->gfx[2].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[2].paletteFile = 0;
    }
    h = o->data->gfx[2].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[2].charFile = 0;
    }
    h = o->data->gfx[2].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[2].screenFile = 0;
    }
    h = o->data->gfx[3].paletteFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[3].paletteFile = 0;
    }
    h = o->data->gfx[3].charFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[3].charFile = 0;
    }
    h = o->data->gfx[3].screenFile;
    if (h != 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, h);
        o->data->gfx[3].screenFile = 0;
    }
}

/* 0x022960A8 */
void func_ov07_022960A8(Ov07Menu *o)
{
    Ov07VramCopy d = {0};
    Ov07ScreenCopy x = {0};
    Ov07Chars *chars;
    Ov07Palette *pal;
    Ov07Screen *scr;
    u32 palSize;

    chars = o->data->gfx[0].chars;
    d.src = chars->data;
    d.dest = sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->data->gfx[0].palette;
    palSize = sub_0207e2e4(o->data->gfx[0].paletteFile, pal) >> 1;
    sub_0204cbb4(0, (u16)palSize, pal->raw);
    o->unk88 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = o->data->gfx[0].screen;
    x.bg = 0;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3d0(&x);

    chars = o->data->gfx[1].chars;
    d.src = chars->data;
    d.dest = sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->data->gfx[1].palette;
    palSize = sub_0207e2e4(o->data->gfx[1].paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    o->unk8C = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = o->data->gfx[1].screen;
    x.bg = 0;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);

    chars = o->data->gfx[2].chars;
    d.src = chars->data;
    d.dest = (u8 *)sub_02002434() + 0x7000;
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->data->gfx[2].palette;
    palSize = sub_0207e2e4(o->data->gfx[2].paletteFile, pal) >> 1;
    sub_0204cba0(0x50, (u16)palSize, pal->raw);
    scr = o->data->gfx[2].screen;
    x.bg = 2;
    x.unk2 = 0x380;
    x.unk4 = 5;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* 0x022963A4 */
void func_ov07_022963A4(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    *(u16 *)0x4000050 = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    *(u16 *)0x4001050 = 0;
}

/* 0x0229644C */
void func_ov07_0229644C(void)
{
    sub_0204edbc(1, 3, 0xf);
    sub_0204edbc(2, 5, 0xf);
    sub_0204edbc(4, 7, 0xf);
    sub_0204edbc(5, 9, 0xf);
    sub_0204edbc(3, 10, 0xf);
    sub_0204edbc(4, 0xb, 0x10);
    sub_0204edbc(5, 0xc, 0x10);
    sub_0204ef08(1, 2, 0xf);
    sub_0204ef08(2, 4, 0xf);
    sub_0204ef08(4, 6, 0xf);
    sub_0204ef08(5, 8, 0xf);
}

/* 0x02296504 */
void func_ov07_02296504(void)
{
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f208(4);
    sub_0204f208(3);
    sub_0204f208(5);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
}

/* 0x02296564 */
void func_ov07_02296564(Ov07Menu *o)
{
    Ov07Desc688C0 d;

    d.f08 = o->data->mon;
    d.f00 = o->unk7F;
    d.f02 = 1;
    d.f04 = 1;
    d.f0c = 0;
    d.f0e = 1;
    d.f12 = 2;
    d.f14 = 0xe;
    d.f16 = 0;
    d.f18 = 0;
    d.f1a = 0;
    d.f1c = 0;
    d.f1e = 0;
    d.f20 = 2;
    d.f22 = 2;
    d.f24 = 0x50;
    d.f26 = 2;
    d.f28 = 9;
    sub_020688c0(0, &d);
}

/* 0x022965E8 */
void func_ov07_022965E8(void)
{
    sub_02068e00(0);
    sub_02068ce0(0);
}

/* 0x02296600 */
void func_ov07_02296600(Ov07Menu *o)
{
    Ov07Desc69768 d;

    sub_02007528(&d, 0, 0x30);
    d.f0c = o->data->mon;
    d.f00 = o->unk80;
    d.f02 = 1;
    d.f04 = 5;
    d.f06 = 1;
    d.f08 = 1;
    d.f10 = 0;
    d.f12 = 1;
    d.f14 = 2;
    d.f16 = 0xe;
    d.f24 = 2;
    d.f26 = 0x50;
    d.f28 = 2;
    d.f2a = 1;
    d.f22 = 2;
    d.f2c = 1;
    sub_02069768(0, &d);
}

/* 0x02296690 */
void func_ov07_02296690(void)
{
    Ov07Menu *r;
    if (data_022A4828.menu == 0) {
        return;
    }
    r = sub_02082478(data_022A4828.id);
    sub_0206a030(0, r->data->mon);
}

/* 0x022966C4 */
void func_ov07_022966C4(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
}

/* 0x022966DC */
void func_ov07_022966DC(Ov07Menu *o)
{
    Ov07Desc69768 d;

    sub_02007528(&d, 0, 0x30);
    d.f0c = o->data->mon;
    d.f00 = o->unk82;
    d.f02 = 1;
    d.f04 = 5;
    d.f06 = 1;
    d.f08 = 1;
    d.f10 = 2;
    d.f12 = 3;
    d.f14 = 4;
    d.f16 = 0xe;
    d.f24 = 2;
    d.f26 = 0x30;
    d.f28 = 2;
    d.f2a = 0;
    d.f22 = 1;
    d.f2c = 1;
    sub_02069768(0, &d);
}

/* 0x02296774 */
void func_ov07_02296774(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
}

/* 0x0229678C */
void func_ov07_0229678C(Ov07Menu *o)
{
    Ov07Desc69768 c;
    Ov07Desc6B654 b;
    Ov07Desc6C64C a;
    Ov07Species *e;
    DigimonData *in;

    e = sub_02032ba4(o->data->mon->species);
    a.f08 = o->data->mon;
    a.f00 = o->unk81;
    a.f02 = 1;
    a.f04 = 0;
    a.f0c = 2;
    a.f10 = 3;
    a.f0e = 4;
    a.f12 = 5;
    a.f14 = 6;
    a.f16 = 7;
    a.f18 = 8;
    a.f1a = 9;
    a.f1c = 10;
    a.f1e = 11;
    a.f20 = 2;
    a.f22 = 1;
    a.f24 = 2;
    a.f26 = 0;
    sub_0206c64c(0, &a);
    in = o->data->mon;
    if (in->level >= e->unk3D) {
        b.f0a = in->equip[0];
    } else {
        b.f0a = 0xffff;
    }
    b.f00 = o->unk80;
    b.f02 = 0;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f0c = 0;
    b.f10 = 1;
    b.f0e = 2;
    b.f12 = 2;
    b.f14 = 0x50;
    b.f16 = 2;
    b.f18 = 1;
    sub_0206b654(0, &b);
    sub_02007528(&c, 0, 0x30);
    c.f0c = o->data->mon;
    c.f00 = o->unk7F;
    c.f02 = 1;
    c.f04 = 5;
    c.f06 = 1;
    c.f08 = 1;
    c.f10 = 3;
    c.f12 = 4;
    c.f14 = 5;
    c.f16 = 0xe;
    c.f24 = 2;
    c.f26 = 0xda;
    c.f28 = 2;
    c.f2a = 1;
    c.f22 = 2;
    c.f2c = 1;
    sub_02069768(0, &c);
}

/* 0x0229693C */
void func_ov07_0229693C(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_0206bcb0(0);
    sub_0206bbcc(0);
    sub_0206d0dc(0);
    sub_0206d084(0);
}

/* 0x02296974 */
void func_ov07_02296974(s16 a0, u8 a1, s32 a2, s16 a3, u16 a4, s32 a5, u16 a6)
{
    sub_0204fe74(a1, a2, a3, 8, 2, 0);
    if (a0 == 0xff) {
        sub_0204ff40(a1);
        return;
    }
    sub_02051724(a1, a2, a3, 8, 2, sub_0203d800(a0), a4 + 0x10001, 2, a6 | 0x80);
}

/* 0x02296A20 */
void func_ov07_02296A20(Ov07Menu *o)
{
    Ov07Species *e;
    Ov07Desc6DE4C b;
    Ov07Desc6E1FC a;
    Ov07Desc69768 c;

    e = sub_02032ba4(o->data->mon->species);
    a.f08 = o->data->mon;
    a.f00 = o->unk82;
    a.f02 = 0;
    a.f04 = 0;
    a.f0c = 2;
    a.f0e = 2;
    a.f10 = 1;
    a.f12 = 2;
    a.f14 = 0;
    sub_0206e1fc(0, &a);
    b.f0a = o->data->mon->skill[0];
    b.f0c = o->data->mon->unk2C[0];
    b.f00 = o->unk81;
    b.f02 = 1;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f10 = 3;
    b.f12 = 1;
    b.f14 = 2;
    b.f16 = 0xc1;
    b.f18 = 2;
    b.f1a = 0;
    sub_0206de4c(0, &b);
    func_ov07_02296974(e->unk2C, o->unk83, 2, 1, 0x177, 2, 0);
    sub_02007528(&c, 0, 0x30);
    c.f0c = o->data->mon;
    c.f00 = o->unk7F;
    c.f02 = 1;
    c.f04 = 5;
    c.f06 = 1;
    c.f08 = 1;
    c.f10 = 0;
    c.f12 = 1;
    c.f14 = 2;
    c.f16 = 0xe;
    c.f24 = 2;
    c.f26 = 0x50;
    c.f28 = 2;
    c.f2a = 1;
    c.f22 = 2;
    c.f2c = 1;
    sub_02069768(0, &c);
}

/* 0x02296BA0 */
void func_ov07_02296BA0(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_0206e4c0(0);
    sub_0206e484(0);
    sub_0206dfdc(0);
    sub_0206df24(0);
}

/* 0x02296BD8 */
void func_ov07_02296BD8(Ov07Menu *o)
{
    Ov07Desc6F0DC m;
    m.a = o->unk82;
    m.b = 0;
    m.c = 0;
    m.d = o->data->mon;
    m.e = 5;
    m.f = 6;
    m.g = 2;
    m.h = 0xb1;
    m.i = 2;
    m.j = 0;
    sub_0206f0dc(0, &m);
}

/* 0x02296C3C */
void func_ov07_02296C3C(Ov07Menu *o)
{
    sub_0206f680(0, o->data->mon);
}

/* 0x02296C54 */
void func_ov07_02296C54(Ov07Menu *o)
{
    sub_0206a030(0, o->data->mon);
}

/* 0x02296C6C */
void func_ov07_02296C6C(Ov07Menu *o)
{
    Ov07Desc6E700 n;
    Ov07Desc6F0DC m;
    Ov07Desc69768 d;

    m.a = o->unk82;
    m.b = 0;
    m.c = 0;
    m.d = o->data->mon;
    m.e = 5;
    m.f = 6;
    m.g = 2;
    m.h = 0xb1;
    m.i = 2;
    m.j = 0;
    sub_0206f0dc(0, &m);
    n.d = sub_0205f804(o->data->mon->id, o->list[4]->row);
    n.a = o->unk81;
    n.b = 0;
    n.c = 0;
    n.e = 3;
    n.f = 4;
    n.g = 2;
    n.h = 1;
    n.i = 2;
    n.j = 0;
    sub_0206e700(0, &n);
    sub_02007528(&d, 0, 0x30);
    d.f0c = o->data->mon;
    d.f00 = o->unk7F;
    d.f02 = 1;
    d.f04 = 5;
    d.f06 = 1;
    d.f08 = 1;
    d.f10 = 0;
    d.f12 = 1;
    d.f14 = 2;
    d.f16 = 0xe;
    d.f24 = 2;
    d.f26 = 0x50;
    d.f28 = 2;
    d.f2a = 1;
    d.f22 = 2;
    d.f2c = 1;
    sub_02069768(0, &d);
}

/* 0x02296DB0 */
void func_ov07_02296DB0(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_0206f5f4(0);
    sub_0206f5c8(0);
    sub_0206eb8c(0);
    sub_0206ead4(0);
}

/* 0x02296DE8 */
void func_ov07_02296DE8(Ov07Menu *o)
{
    s32 i;
    s32 k;
    Ov07Cursor *r;

    func_ov07_0229A94C();
    o->handle4C[1] = sub_0202a7c4(0x30, o->list[0]->row, func_ov07_02296F6C);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A45A8[k], data_022A45A8[k + 1], data_022A45A8[k + 2], data_022A45A8[k + 3], 0,
                     o->handle4C[1]);
        i = i + 1;
        k = k + 4;
    } while (i < 8);
    r = sub_02082478(o->handle4C[1]);
    r->unk50 = 0;
    r->unk54 = 0x10;
    r->unk55 = 0;
    r->unk56 = 1;
    r->unk57 = 0;
    r->unk58 = 0;
    r->unk59 = 0;
    r->unk5A = 1;
    sub_02002860(0x4000050, 8, 0x17, 10, 12);
    o->data->sprite348 = sub_0207a944(0x179, 0xb8, 0x98, 12, 0);
}

/* 0x02296EE4 */
void func_ov07_02296EE4(Ov07Menu *o)
{
    sub_0207ac54(o->data->sprite348);
    o->data->sprite348 = -1;
    func_ov07_0229A9F4(0, 0, 0, 0, 0, 0);
    func_ov07_0229A9F4(0, 0, 0, 0, 0, 1);
    if (o->handle4C[1] == -1) {
        return;
    }
    sub_0202b404(o->handle4C[1]);
    o->handle4C[1] = -1;
}

/* 0x02296F6C */
void func_ov07_02296F6C(s32 sel, s32 unused, Ov07Cursor *ctx)
{
    s32 r4;
    Ov07Menu *obj;
    s32 n;
    s32 i;
    DigimonData *v;
    s32 arr[3];

    obj = sub_02082478(data_022A4828.id);
    r4 = sub_020824b8(ctx);
    if (ctx->unk56 == 1) {
        sel = obj->list[0]->row;
        obj->list[0]->row = -1;
    }
    sub_02073f5c(0, 1);
    sub_02073f5c(1, 1);
    sub_02073f5c(2, 1);
    sub_02073f5c(3, 1);
    sub_02073f5c(4, 1);
    sub_02073f5c(5, 1);
    sub_0208118c();
    sub_0208119c();

    switch (sel) {
    case 0:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        for (n = 0; n < 2; n++) {
            if (ctx->unk54 & 0x10) {
                break;
            }
            ctx->unk54 <<= 1;
        }
        if (n == 2) {
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = sel;
        } else if (n == 1) {
            sub_0202b7fc(1, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 1;
        } else {
            sub_0202b7fc(2, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 2;
        }
        ctx->unk56 = 1;
        break;
    case 1:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->unk54 & 0x10) {
                break;
            }
            ctx->unk54 <<= 1;
        }
        if (n == 1) {
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = sel;
        } else {
            sub_0202b7fc(2, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 2;
        }
        ctx->unk56 = 1;
        break;
    case 2:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        obj->list[0]->unkA = obj->list[0]->row;
        obj->list[0]->row = sel;
        ctx->unk56 = 1;
        break;
    case 3:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->unk54 & 1) {
                break;
            }
            ctx->unk54 >>= 1;
        }
        if (n == 1) {
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = sel;
        } else {
            sub_0202b7fc(2, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 2;
        }
        ctx->unk56 = 1;
        break;
    case 4:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        for (n = 0; n < 2; n++) {
            if (ctx->unk54 & 1) {
                break;
            }
            ctx->unk54 >>= 1;
        }
        if (n == 2) {
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = sel;
        } else if (n == 1) {
            sub_0202b7fc(3, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 3;
        } else {
            sub_0202b7fc(2, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 2;
        }
        ctx->unk56 = 1;
        break;
    case 5:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->unk54 & 8) {
                break;
            }
            ctx->unk54 <<= 1;
        }
        if (n == 1) {
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = sel;
        } else {
            sub_0202b7fc(6, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 6;
        }
        ctx->unk56 = 1;
        break;
    case 6:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        obj->list[0]->unkA = obj->list[0]->row;
        obj->list[0]->row = sel;
        ctx->unk56 = 1;
        break;
    case 7:
        if (obj->list[0]->row == sel) {
            break;
        }
        ctx->unk54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->unk54 & 2) {
                break;
            }
            ctx->unk54 >>= 1;
        }
        if (n == 1) {
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = sel;
        } else {
            sub_0202b7fc(6, r4);
            obj->list[0]->unkA = obj->list[0]->row;
            obj->list[0]->row = 6;
        }
        ctx->unk56 = 1;
        break;
    }

    if (ctx->unk56 == 1) {
        ctx->unk56 = 0;
        sub_02002860(0x4000050, 8, 0x17, 0xa, 0xc);
        if (obj->list[0]->row < 5) {
            func_ov07_0229A9F4(0, 0, 0, 0, 0, 1);
            func_ov07_0229A9F4(ctx->unk54 & 0x10, ctx->unk54 & 8, ctx->unk54 & 4, ctx->unk54 & 2, ctx->unk54 & 1, 0);
            sub_020742d0(arr, ctx->unk54, 0);
            for (i = 0; i < 3; i++) {
                v = sub_02032ae4(arr[i]);
                obj->data->mon = v;
                if (v != 0) {
                    break;
                }
            }
            func_ov07_02296690();
            func_ov07_0229AC84();
        } else {
            func_ov07_0229A9F4(0, 0, 0, 0, 0, 0);
            func_ov07_0229A9F4(ctx->unk54 & 0x10, ctx->unk54 & 8, ctx->unk54 & 4, ctx->unk54 & 2, ctx->unk54 & 1, 1);
            sub_020742d0(arr, ctx->unk54, 1);
            for (i = 0; i < 3; i++) {
                v = sub_02032ae4(arr[i]);
                obj->data->mon = v;
                if (v != 0) {
                    break;
                }
            }
            func_ov07_02296690();
            func_ov07_0229AC84();
        }
        sub_0207c034(obj->data->sprite320, obj->list[0]->row, -1);
    }

    switch (ctx->unk57) {
    case 0:
        if ((sub_02080abc() & 1) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
            if (obj->data->mon != 0) {
                sub_0204bfa4(1);
                obj->state = 0x3f2;
            }
        } else if ((sub_02080abc() & 0x400) || sub_0202bf7c(obj->data->sprite348) != 0) {
            if (obj->data->mon != 0) {
                sub_0204bfa4(1);
                ctx->unk58 = obj->list[0]->row;
                ctx->unk57 = 0xa;
            }
        } else if ((sub_02080abc() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            sub_0204bfa4(3);
            obj->state = 0x2332;
        }
        break;

    case 0xa:
        ctx->unk59 += ctx->unk5A;
        sub_0204c8ac(((sub_02073fc0(ctx->unk58) + 5) << 4) + 0x900, 0x10, ctx->unk59);
        if (ctx->unk59 >= 0x10 || ctx->unk59 <= 0) {
            ctx->unk5A *= -1;
        }
        if ((sub_02080abc() & 0x400) || sub_0202b828(r4) != 0) {
            if (ctx->unk58 < 5) {
                if (obj->list[0]->row < 5) {
                    sub_0204bfa4(1);
                    sub_0204c8ac(((sub_02073fc0(ctx->unk58) + 5) << 4) + 0x900, 0x10, 0);
                    sub_02073e78(ctx->unk58, obj->list[0]->row);
                    sub_02033028(ctx->unk58, obj->list[0]->row);
                    ctx->unk57 = 0;
                    ctx->unk56 = 1;
                    ctx->unk59 = 0;
                    ctx->unk5A = 1;
                } else if (obj->data->mon != 0) {
                    sub_0204bfa4(1);
                    sub_0204c8ac(((sub_02073fc0(ctx->unk58) + 5) << 4) + 0x900, 0x10, 0);
                    sub_02073e78(ctx->unk58, obj->list[0]->row);
                    sub_02033028(ctx->unk58, obj->list[0]->row);
                    ctx->unk57 = 0;
                    ctx->unk56 = 1;
                    ctx->unk59 = 0;
                    ctx->unk5A = 1;
                }
            } else if (obj->list[0]->row < 5) {
                if (obj->data->mon != 0) {
                    sub_0204bfa4(1);
                    sub_0204c8ac(((sub_02073fc0(ctx->unk58) + 5) << 4) + 0x900, 0x10, 0);
                    sub_02073e78(ctx->unk58, obj->list[0]->row);
                    sub_02033028(ctx->unk58, obj->list[0]->row);
                    ctx->unk57 = 0;
                    ctx->unk56 = 1;
                    ctx->unk59 = 0;
                    ctx->unk5A = 1;
                }
            }
        } else if ((sub_02080abc() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            sub_0204bfa4(3);
            sub_0204c8ac(((sub_02073fc0(ctx->unk58) + 5) << 4) + 0x900, 0x10, 0);
            ctx->unk57 = 0;
            ctx->unk56 = 1;
            ctx->unk59 = 0;
            ctx->unk5A = 1;
        }
        break;
    }
}

/* 0x022978F0 */
void func_ov07_022978F0(Ov07Menu *o)
{
    s32 i;
    s32 j;
    s32 k;
    Ov07Ring *r;
    u8 *p;

    o->data->sprites[0] = sub_0207a944(0x1f9, 0xc4, 0x1c, 5, 0);
    o->data->sprites[1] = sub_0207a944(0x1f9, 0xe4, 0x32, 5, 0);
    o->data->sprites[2] = sub_0207a944(0x1f9, 0xd8, 0x54, 5, 0);
    o->data->sprites[3] = sub_0207a944(0x1f9, 0xb0, 0x54, 5, 0);
    o->data->sprites[4] = sub_0207a944(0x1f9, 0xa4, 0x32, 5, 0);
    i = 0;
    do {
        sub_0207c21c(o->data->sprites[i], 0x10);
        sub_0207d260(o->data->sprites[i], 0);
        i++;
    } while (i < 5);
    sub_0207c034(o->data->sprites[0], 0, -1);
    sub_0207c034(o->data->sprites[1], 6, -1);
    sub_0207c034(o->data->sprites[2], 0xc, -1);
    sub_0207c034(o->data->sprites[3], 9, -1);
    sub_0207c034(o->data->sprites[4], 3, -1);
    o->handle4C[2] = sub_0202a7c4(0x38, o->list[1]->row, func_ov07_02297C24);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A4520[k], data_022A4520[k + 1], data_022A4520[k + 2], data_022A4520[k + 3], 0,
                     o->handle4C[2]);
        i = i + 1;
        k = k + 4;
    } while (i < 5);
    r = sub_02082478(o->handle4C[2]);
    r->unk50 = 0;
    p = &r->unk50;
    for (j = 0; j < 5; j++) {
        p[j + 1] = j;
    }
    sub_0207d320(o->data->sprites[0], p[1] + 0x40);
    sub_0207d320(o->data->sprites[1], p[2] + 0x40);
    sub_0207d320(o->data->sprites[2], p[3] + 0x40);
    sub_0207d320(o->data->sprites[3], p[4] + 0x40);
    sub_0207d320(o->data->sprites[4], p[5] + 0x40);
    p[6] = 0;
    p[7] = 0;
    *(s16 *)(p + 8) = 0;
    *(s16 *)(p + 10) = 0;
    p[12] = 1;
}

/* 0x02297B98 */
void func_ov07_02297B98(Ov07Menu *o)
{
    Ov07Ring *r;
    sub_02067514(2, 0);
    r = sub_02082478(o->handle4C[2]);
    r->unk50 = 0x14;
}

/* 0x02297BC0 */
void func_ov07_02297BC0(Ov07Menu *o)
{
    s32 i;
    for (i = 0; i < 5; i++) {
        sub_0207ac54(o->data->sprites[i]);
    }
    if (o->handle4C[2] == -1) {
        return;
    }
    sub_0202b404(o->handle4C[2]);
    o->handle4C[2] = -1;
}

/* 0x02297C08 */
u8 func_ov07_02297C08(Ov07Menu *o)
{
    return o->handle4C[2] == -1;
}

/* Task callback registered by 0x022978F0 (ov07 twin of arm9 0x0205DBC4). */
/* one position block: angle a (s16) wrapped to 0..255, writes two halfwords of the sub_0207c2f4(K) record */
#define POSBLK(K) do { \
    if (a < 0) a += 0xff; \
    a %= 0x100; \
    pb = sub_0207c2f4(K); \
    pb->x = o->unk57 * data_02100B08[a] / 0x100 + 0xc4; \
    pb->y = o->unk57 * data_02100D08[a] / 0x100 + 0x3c; \
} while (0)
/* the five-block chain shared by states 1 and 0x15 */
#define POS_CHAIN(X0) do { \
    a = (X0); \
    POSBLK(p5->data->sprites[0]); \
    a += 0x33; \
    POSBLK(p5->data->sprites[1]); \
    a += 0x33; \
    POSBLK(p5->data->sprites[2]); \
    a += 0x33; \
    POSBLK(p5->data->sprites[3]); \
    a += 0x33; \
    POSBLK(p5->data->sprites[4]); \
} while (0)
/* 0x02297C24 */
void func_ov07_02297C24(s32 a0, s32 a1, Ov07Ring *o)
{
    s32 t4;
    Ov07Menu *p5;
    Ov07Sprite *pb;
    s32 st;
    s32 i;
    s16 a;
    s32 v;
    s32 old;

    (void)a1;
    p5 = sub_02082478(data_022A4828.id);
    t4 = sub_020824b8(o);
    sub_0208118c();
    sub_0208119c();

    st = o->unk50;
    switch (st) {
    case 0:
        goto L_a8;
    case 1:
        goto L_cc;
    case 2:
        goto L_3dc;
    case 0xa:
        goto L_7ec;
    case 0x14:
        goto L_4d0;
    case 0x15:
        goto L_4f4;
    case 0x16:
        goto L_7dc;
    default:
        return;
    }

L_a8:
    o->unk56 = 0x22;
    o->unk57 = 0xff;
    o->unk50 = o->unk50 + 1;
    return;

L_cc:
    i = 0;
    do {
        sub_0207c284(p5->data->sprites[i], 0x10);
        i++;
    } while (i < 5);
    v = o->unk56 + 4;
    if ((s16)v < 0xff) {
        o->unk56 = (u8)v;
    } else {
        o->unk56 = 0xff;
        o->unk50 = o->unk50 + 1;
    }
    o->unk57 = o->unk57 - 4;
    if (o->unk57 <= 0x22) {
        o->unk57 = 0x22;
    }
    POS_CHAIN((s16)(o->unk56 - 0x40));
    return;

L_3dc:
    switch (p5->list[1]->row) {
    case 0:
        sub_0207c034(p5->data->sprites[0], 1, -1);
        break;
    case 1:
        sub_0207c034(p5->data->sprites[1], 7, -1);
        break;
    case 2:
        sub_0207c034(p5->data->sprites[2], 0xd, -1);
        break;
    case 3:
        sub_0207c034(p5->data->sprites[3], 0xa, -1);
        break;
    case 4:
        sub_0207c034(p5->data->sprites[4], 4, -1);
        break;
    }
    sub_020673dc((u16)(p5->list[1]->row + 6), &p5->data->slot1F0, 2, 0, 2, 0);
    sub_0202b7fc(p5->list[1]->row, p5->handle4C[2]);
    p5->unk90 = 0;
    o->unk50 = 0xa;
    return;

L_4d0:
    o->unk56 = 0xff;
    o->unk57 = 0x22;
    o->unk50 = o->unk50 + 1;
    return;

L_4f4:
    o->unk56 = o->unk56 - 8;
    if (o->unk56 > 0x22) {
        goto L_520;
    }
    o->unk56 = 0x22;
    o->unk50 = o->unk50 + 1;

L_520:
    v = o->unk57 + 8;
    if ((s16)v >= 0xff) {
        o->unk57 = 0xff;
    } else {
        o->unk57 = (u8)v;
    }
    POS_CHAIN((s16)(o->unk56 - 0x40));
    return;

L_7dc:
    func_ov07_02297BC0(p5);
    return;

L_7ec:
    if (p5->unk90 == 0) {
        p5->unk90 = 1;
        o->unk5C = 1;
    }
    switch (a0) {
    case 0:
        if (p5->list[1]->row == a0) break;
        sub_0204bfa4(0);
        p5->list[1]->row = a0;
        o->unk5C = 1;
        break;
    case 1:
        if (p5->list[1]->row == a0) break;
        sub_0204bfa4(0);
        p5->list[1]->row = a0;
        o->unk5C = 1;
        break;
    case 2:
        if (p5->list[1]->row == a0) break;
        sub_0204bfa4(0);
        p5->list[1]->row = a0;
        o->unk5C = 1;
        break;
    case 3:
        if (p5->list[1]->row == a0) break;
        sub_0204bfa4(0);
        p5->list[1]->row = a0;
        o->unk5C = 1;
        break;
    case 4:
        if (p5->list[1]->row == a0) break;
        sub_0204bfa4(0);
        p5->list[1]->row = a0;
        o->unk5C = 1;
        break;
    }
    if (o->unk5C != 1) {
        goto L_c3c;
    }
    o->unk5C = 0;
    sub_020673dc((u16)(p5->list[1]->row + 6), &p5->data->slot1F0, 2, 0, 2, 0);
    sub_0207c034(p5->data->sprites[0], 0, -1);
    sub_0207c034(p5->data->sprites[1], 6, -1);
    sub_0207c034(p5->data->sprites[2], 0xc, -1);
    sub_0207c034(p5->data->sprites[3], 9, -1);
    sub_0207c034(p5->data->sprites[4], 3, -1);
    switch (p5->list[1]->row) {
    case 0:
        sub_0207c034(p5->data->sprites[0], 1, -1);
        old = o->unk51;
        if (o->unk52 < old) o->unk52 = o->unk52 + 1;
        if (o->unk53 < old) o->unk53 = o->unk53 + 1;
        if (o->unk54 < old) o->unk54 = o->unk54 + 1;
        if (o->unk55 < old) o->unk55 = o->unk55 + 1;
        o->unk51 = 0;
        break;
    case 1:
        sub_0207c034(p5->data->sprites[1], 7, -1);
        old = o->unk52;
        if (o->unk51 < old) o->unk51 = o->unk51 + 1;
        if (o->unk53 < old) o->unk53 = o->unk53 + 1;
        if (o->unk54 < old) o->unk54 = o->unk54 + 1;
        if (o->unk55 < old) o->unk55 = o->unk55 + 1;
        o->unk52 = 0;
        break;
    case 2:
        sub_0207c034(p5->data->sprites[2], 0xd, -1);
        old = o->unk53;
        if (o->unk51 < old) o->unk51 = o->unk51 + 1;
        if (o->unk52 < old) o->unk52 = o->unk52 + 1;
        if (o->unk54 < old) o->unk54 = o->unk54 + 1;
        if (o->unk55 < old) o->unk55 = o->unk55 + 1;
        o->unk53 = 0;
        break;
    case 3:
        sub_0207c034(p5->data->sprites[3], 0xa, -1);
        old = o->unk54;
        if (o->unk51 < old) o->unk51 = o->unk51 + 1;
        if (o->unk52 < old) o->unk52 = o->unk52 + 1;
        if (o->unk53 < old) o->unk53 = o->unk53 + 1;
        if (o->unk55 < old) o->unk55 = o->unk55 + 1;
        o->unk54 = 0;
        break;
    case 4:
        sub_0207c034(p5->data->sprites[4], 4, -1);
        old = o->unk55;
        if (o->unk51 < old) o->unk51 = o->unk51 + 1;
        if (o->unk52 < old) o->unk52 = o->unk52 + 1;
        if (o->unk53 < old) o->unk53 = o->unk53 + 1;
        if (o->unk54 < old) o->unk54 = o->unk54 + 1;
        o->unk55 = 0;
        break;
    }
    sub_0207d320(p5->data->sprites[0], (u16)(o->unk51 + 0x40));
    sub_0207d320(p5->data->sprites[1], (u16)(o->unk52 + 0x40));
    sub_0207d320(p5->data->sprites[2], (u16)(o->unk53 + 0x40));
    sub_0207d320(p5->data->sprites[3], (u16)(o->unk54 + 0x40));
    sub_0207d320(p5->data->sprites[4], (u16)(o->unk55 + 0x40));

L_c3c:
    if (sub_02080abc() & 1) {
        if (sub_0208113c() == 0) {
            goto L_c80;
        }
    }
    if (sub_0202b828(t4) != 0) {
        goto L_c80;
    }
    if (sub_020801a8(0x38, 0xa8, 0x38, 0x10) == 0) {
        goto L_c98;
    }

L_c80:
    sub_0204bfa4(1);
    p5->state = 0x456;
    return;

L_c98:
    if (sub_02080abc() & 2) {
        goto L_cc4;
    }
    if (sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) {
        return;
    }

L_cc4:
    sub_0204bfa4(3);
    p5->state = 0x2396;
}

/* 0x02298914 */
void func_ov07_02298914(Ov07Menu *o)
{
    s32 i;
    s32 k;

    o->list[2]->row = 0;
    o->handle4C[3] = sub_0202a7c4(0x3a, o->list[2]->row, func_ov07_02298A38);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A4578[k], data_022A4578[k + 1], data_022A4578[k + 2], data_022A4578[k + 3], 0,
                     o->handle4C[3]);
        i = i + 1;
        k = k + 4;
    } while (i < 6);
    sub_02082478(o->handle4C[3]);
    sub_0204c8ac(o->list[2]->row + 0x31, 1, 8);
    o->unk9C = sub_0207a944(0xea, 0x3e7, 0x3e7, 0xc, 0);
    sub_0207c034(o->unk9C, 1, -1);
    sub_0207d320(o->unk9C, 0);
}

/* 0x022989F8 */
void func_ov07_022989F8(Ov07Menu *o)
{
    sub_0204c8ac(0x31, 6, 0);
    if (o->handle4C[3] != -1) {
        sub_0202b404(o->handle4C[3]);
        o->handle4C[3] = -1;
    }
    sub_0207ac54(o->unk9C);
}

/* 0x02298A38 */
void func_ov07_02298A38(s32 a, s32 b, Ov07Button *c)
{
    s32 q;
    u32 g;
    Ov07Menu *r;
    u32 f;

    r = sub_02082478(data_022A4828.id);
    sub_020824b8(c);
    q = 0;
    sub_0208118c();
    sub_0208119c();
    f = sub_02080abc();
    g = sub_02080aac();
    if ((f & 0x400) != 0 && r->unk98 == -1 && b < 4 && r->data->mon->equip[b] != 0xffff) {
        sub_0204bfa4(5);
        r->unk98 = b;
        sub_0207c37c(r->unk9C, 0x20, b * 16 + 0x28);
    }
    if (r->unk98 != -1 && (b >= 4 || r->data->mon->equip[b] == 0xffff)) {
        c->unk26 = r->unk98;
        c->unk28 = r->unk98;
        return;
    }
    if (r->unk98 != -1 && (g & 0x400) == 0) {
        sub_0204bfa4(5);
        r->unk98 = -1;
        sub_0207c37c(r->unk9C, 999, 999);
    }
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (r->list[2]->row != a) {
            r->list[2]->row = a;
            q = 1;
            if (r->unk98 != -1) {
                u16 t0 = r->data->mon->equip[r->unk98];
                r->data->mon->equip[r->unk98] = r->data->mon->equip[a];
                r->data->mon->equip[a] = t0;
                r->unk98 = a;
                sub_0206d2d8(0, r->data->mon);
                sub_0206d180(0);
                sub_0207c37c(r->unk9C, 0x20, a * 16 + 0x28);
            }
        }
        break;
    }
    if (q == 1) {
        sub_0204bfa4(0);
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(r->list[2]->row + 0x31, 1, 8);
        if (r->list[2]->row == 5) {
            Ov07Species *sp = sub_02032ba4(r->data->mon->species);
            sub_0206bd38(0, sp->unk2E);
        } else {
            sub_0206bd38(0, r->data->mon->equip[r->list[2]->row]);
        }
    } else if ((sub_02080abc() & 0x800) != 0 || func_ov07_022935E4(0xa0, 0x84, 0x4c, 0x10) != 0) {
        sub_0204bfa4(0xd);
        sub_0206d49c(0, r->data->mon);
    } else if ((sub_02080abc() & 2) != 0 || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        r->unk98 = -1;
        r->state = 0x23f0;
    }
}

/* 0x02298D0C */
void func_ov07_02298D0C(Ov07Menu *o)
{
    s32 i;
    s32 k;

    o->list[3]->row = 0;
    o->handle4C[3] = sub_0202a7c4(0x30, o->list[3]->row, func_ov07_02298E34);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A44F8[k], data_022A44F8[k + 1], data_022A44F8[k + 2], data_022A44F8[k + 3], 0,
                     o->handle4C[3]);
        i = i + 1;
        k = k + 4;
    } while (i < 5);
    sub_02082478(o->handle4C[3]);
    sub_0204c8ac(o->list[3]->row + 0x37, 1, 8);
    o->data->sprite34C = sub_0207a944(0x1f6, 200, 0x70, 4, 0);
    sub_0207c034(o->data->sprite34C, 2, -1);
}

/* 0x02298DF0 */
void func_ov07_02298DF0(Ov07Menu *o)
{
    sub_0204c8ac(0x37, 5, 0);
    if (o->handle4C[3] != -1) {
        sub_0202b404(o->handle4C[3]);
        o->handle4C[3] = -1;
    }
    sub_0207ac54(o->data->sprite34C);
}

/* 0x02298E34 */
void func_ov07_02298E34(s32 a, s32 b, void *c)
{
    Ov07Menu *r;
    s32 ch;
    Ov07List *t;
    r = sub_02082478(data_022A4828.id);
    sub_020824b8(c);
    ch = 0;
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        t = r->list[3];
        if (t->row != a) {
            ch = 1;
            t->row = a;
        }
    }
    if (ch == 1) {
        sub_0204c8ac(0x37, 5, 0);
        sub_0204c8ac(r->list[3]->row + 0x37, 1, 8);
        switch (r->list[3]->row) {
        case 0:
            sub_0206dfe0(0, r->data->mon->skill[0], r->data->mon->unk2C[0]);
            break;
        case 1:
            sub_0206dfe0(0, r->data->mon->skill[1], r->data->mon->unk2C[1]);
            break;
        case 2:
            sub_0206dfe0(0, r->data->mon->skill[2], r->data->mon->unk2C[2]);
            break;
        case 3:
            sub_0206dfe0(0, r->data->mon->skill[3], r->data->mon->unk2C[3]);
            break;
        case 4: {
            Ov07Species *sp = sub_02032ba4(r->data->mon->species);
            sub_0206dfe0(0, sp->unk2C, -1);
            break;
        }
        }
    }
    if ((sub_02080abc() & 2) == 0 && sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) return;
    sub_0204bfa4(3);
    r->state = 0x23fa;
}

/* 0x02298FB0 */
void func_ov07_02298FB0(Ov07Menu *o)
{
    s32 i;
    s32 k;
    ItemSlot *e;

    o->list[4]->unkA = 0;
    o->list[4]->row = o->list[4]->unkA;
    o->handle4C[4] = sub_0202a7c4(0x30, o->list[4]->row, func_ov07_02299194);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A44C0[k], data_022A44C0[k + 1], data_022A44C0[k + 2], data_022A44C0[k + 3], 0,
                     o->handle4C[4]);
        i = i + 1;
        k = k + 4;
    } while (i < 3);
    sub_0204c8ac(o->list[4]->row + 0x37, 1, 8);
    switch (o->list[4]->row) {
    case 0:
        e = sub_0205f190(o->data->mon->id, 0);
        if (e != 0) {
            sub_0206ebf4(0, e->kind);
        } else {
            sub_0206ebf4(0, 0xffff);
        }
        break;
    case 1:
        e = sub_0205f190(o->data->mon->id, 1);
        if (e != 0) {
            sub_0206ebf4(0, e->kind);
        } else {
            sub_0206ebf4(0, 0xffff);
        }
        break;
    case 2:
        e = sub_0205f190(o->data->mon->id, 2);
        if (e != 0) {
            sub_0206ebf4(0, e->kind);
        } else {
            sub_0206ebf4(0, 0xffff);
        }
        break;
    }
    func_ov07_02296C54(o);
}

/* 0x0229913C */
void func_ov07_0229913C(Ov07Menu *o)
{
    sub_0204c8ac(0x37, 4, 0);
    if (o->handle4C[4] == -1) {
        return;
    }
    sub_0202b404(o->handle4C[4]);
    o->handle4C[4] = -1;
}

/* 0x02299174 */
void func_ov07_02299174(Ov07Menu *o)
{
    sub_0202b7b8(o->handle4C[4]);
}

/* 0x02299184 */
void func_ov07_02299184(Ov07Menu *o)
{
    sub_0202b7d4(o->handle4C[4]);
}

/* 0x02299194 */
void func_ov07_02299194(s32 a, s32 b, void *c)
{
    s32 changed;
    Ov07Menu *o;
    ItemSlot *e;

    o = sub_02082478(data_022A4828.id);
    changed = 0;
    sub_020824b8(c);
    sub_0208118c();
    sub_0208119c();
    switch (a) {
    case 0:
        if (o->list[4]->row != a) {
            o->list[4]->row = a;
            changed = 1;
        }
        break;
    case 1:
        if (o->list[4]->row != a) {
            o->list[4]->row = a;
            changed = 1;
        }
        break;
    case 2:
        if (o->list[4]->row != a) {
            o->list[4]->row = a;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        sub_0204c8ac(0x37, 4, 0);
        sub_0204c8ac(o->list[4]->row + 0x37, 1, 8);
        switch (o->list[4]->row) {
        case 0:
            e = sub_0205f190(o->data->mon->id, 0);
            if (e != 0) {
                sub_0206ebf4(0, e->kind);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            break;
        case 1:
            e = sub_0205f190(o->data->mon->id, 1);
            if (e != 0) {
                sub_0206ebf4(0, e->kind);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            break;
        case 2:
            e = sub_0205f190(o->data->mon->id, 2);
            if (e != 0) {
                sub_0206ebf4(0, e->kind);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            break;
        }
    }
    if ((sub_02080abc() & 1) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(1);
        o->state = 0x4dd;
        sub_020677e0();
        func_ov07_02299174(o);
        return;
    }
    if ((sub_02080abc() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        o->state = 0x2418;
    }
}

/* 0x022993BC */
void func_ov07_022993BC(Ov07Menu *o)
{
    s32 i;
    Ov07Sprite *s;
    s32 id;

    id = o->list[4]->row;
    o->data->sprite33C = sub_0207a944(0x205, data_022A44C0[id * 4], data_022A44C0[id * 4 + 1], 7, 0);
    s = sub_0207c2f4(o->data->sprite33C);
    o->list[5]->unkA = 0;
    o->list[5]->row = o->list[5]->unkA;
    o->handle4C[5] = sub_0202a7c4(0x30, o->list[5]->row, func_ov07_022994D8);
    for (i = 0; i < 3; i++) {
        sub_0202b93c(s->x, s->y + i * 0x10 + 0x18, 0x50, 0x10, 0, o->handle4C[5]);
    }
}

/* 0x022994A4 */
void func_ov07_022994A4(Ov07Menu *o)
{
    sub_0207ac54(o->data->sprite33C);
    if (o->handle4C[5] == -1) {
        return;
    }
    sub_0202b404(o->handle4C[5]);
    o->handle4C[5] = -1;
}

/* 0x022994D8 */
void func_ov07_022994D8(s32 a, s32 b, void *c)
{
    s32 q;
    s32 f;
    ItemSlot *e;
    Ov07Menu *r;

    r = sub_02082478(data_022A4828.id);
    f = 0;
    q = sub_020824b8(c);
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        Ov07List *p = r->list[5];
        if (p->row != a) {
            f = 1;
            p->row = a;
        }
    }
    if (f == 1) {
        sub_0207c034(r->data->sprite33C, r->list[5]->row, -1);
    }
    if ((sub_02080abc() & 1) != 0 || sub_0202b828(q) != 0) {
        switch (r->list[5]->row) {
        case 0:
            sub_0204bfa4(1);
            sub_020677e0();
            r->data->unk350 = r->list[4]->row;
            r->list[6]->row = r->list[4]->row;
            switch (r->list[4]->row) {
            case 0:
                r->data->last = sub_0205f190(r->data->mon->id, 0);
                break;
            case 1:
                r->data->last = sub_0205f190(r->data->mon->id, 1);
                break;
            case 2:
                r->data->last = sub_0205f190(r->data->mon->id, 2);
                break;
            }
            r->state = 0x8c5;
            break;
        case 1:
            sub_0204bfa4(1);
            sub_020677e0();
            switch (r->list[4]->row) {
            case 0:
                sub_0205f204(r->data->mon->id, 0);
                break;
            case 1:
                sub_0205f204(r->data->mon->id, 1);
                break;
            case 2:
                sub_0205f204(r->data->mon->id, 2);
                break;
            }
            func_ov07_02296C3C(r);
            func_ov07_02296C54(r);
            e = sub_0205f190(r->data->mon->id, r->list[4]->row);
            if (e != 0) {
                sub_0206ebf4(0, e->kind);
            } else {
                sub_0206ebf4(0, 0xffff);
            }
            r->state = 0x1095;
            break;
        case 2:
            sub_0204bfa4(3);
            sub_020677e0();
            r->state = 0x1095;
            break;
        }
    } else if ((sub_02080abc() & 2) != 0 || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        r->state = 0x1095;
    }
}

/* 0x02299774 */
void func_ov07_02299774(Ov07Menu *o)
{
    s32 i;
    s32 k;

    o->data->sprite340 = sub_0207a944(0x1ff, 0x3e7, 0x3e7, 8, 0);
    o->handle6C[0] = sub_0202a7c4(0x30, o->list[6]->row, func_ov07_02299874);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A44A8[k], data_022A44A8[k + 1], data_022A44A8[k + 2], data_022A44A8[k + 3], 0,
                     o->handle6C[0]);
        i = i + 1;
        k = k + 4;
    } while (i < 3);
    sub_0207c034(o->data->sprite340, o->list[6]->row, -1);
}

/* 0x02299830 */
void func_ov07_02299830(Ov07Menu *o)
{
    sub_0207ac54(o->data->sprite340);
    if (o->handle6C[0] == -1) {
        return;
    }
    sub_0202b404(o->handle6C[0]);
    o->handle6C[0] = -1;
}

/* 0x02299864 */
void func_ov07_02299864(Ov07Menu *o)
{
    sub_0202b7b8(o->handle6C[0]);
}

/* 0x02299874 */
void func_ov07_02299874(s32 a, s32 b, void *c)
{
    s32 r;
    Ov07Menu *o;
    s32 f;

    o = sub_02082478(data_022A4828.id);
    f = 0;
    r = sub_020824b8(c);
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        if (o->list[6]->row != a) {
            o->list[6]->row = a;
            f = 1;
        }
    }
    if (f == 1) {
        sub_0207c034(o->data->sprite340, o->list[6]->row, -1);
    }
    if ((sub_02080abc() & 1) == 0 && sub_0202b828(r) == 0) {
        return;
    }
    sub_0204bfa4(1);
    switch (o->list[6]->row) {
    case 0:
        func_ov07_02299864(o);
        sub_020677e0();
        o->state = 0x51e;
        break;
    case 1:
        func_ov07_02299864(o);
        sub_020677e0();
        o->state = 0x906;
        break;
    case 2:
        func_ov07_02299864(o);
        sub_020677e0();
        o->state = 0xcee;
        break;
    }
}

/* Opens the item list window: collects the entries, restores the cursor, sets up the scroll bar,
   the text list and one icon per visible row. */
/* 0x02299984 */
void func_ov07_02299984(Ov07Menu *work)
{
    Ov07List *sel = work->list[7];
    Ov07Window *win;
    u16 **names;
    Ov07ListSetup list;
    Ov07BarSetup bar;
    s32 i;

    sub_0205f6e0(work->data->ids, g_021357C8.bag);
    for (i = 0; i < 0x92; i++) {
        work->data->names[i] = sub_0203d528(i + 0x8f);
    }
    names = work->data->names;
    sub_0205f748(work->data->items, g_021357C8.bag);
    sel->row = 0;
    sel->top = 0;
    if (work->data->last) {
        for (i = 0; i < 99; i++) {
            if (work->data->items[i] == work->data->last) {
                if (i >= 6) {
                    sel->row = 5;
                    sel->top = i - 5;
                } else {
                    sel->row = i;
                    sel->top = 0;
                }
            }
        }
    }
    sel->count = sub_0205f5e8();
    sel->visible = sel->count;
    sel->topMax = 0;
    if (sel->count > 6) {
        work->data->barSprite = sub_0207a944(0x15c, 0, 0, 9, 0);
        sel->visible = 6;
        sel->topMax = sel->count - 6;
        bar.pos = sel->top;
        bar.page = 6;
        bar.count = sel->count;
        bar.x = 0xf0;
        bar.y = 0x28;
        bar.w = 0x10;
        bar.h = 0x60;
        bar.sprite = work->data->barSprite;
        bar.ofsX = 0;
        bar.ofsY = -8;
        work->handle4C[0] = sub_020774a4(0, &bar);
    }
    if (sel->row >= sel->count) {
        sel->row = sel->count - 1;
    }
    if (sel->top > sel->topMax) {
        sel->top = sel->topMax;
    }
    list.names = names;
    list.ids = work->data->ids;
    list.unk8 = 2;
    list.unk9 = 10;
    list.unkA = 0xb1;
    list.unkC = 2;
    list.unkE = -1;
    list.visible = sel->visible;
    list.count = sel->count;
    list.unk14 = data_022A4490;
    list.unk18 = 0;
    list.unk1A = 1;
    list.top = sel->top;
    list.text = work->data->rows;
    list.win = work->unk82;
    for (i = 0; i < 8; i++) {
        list.grey[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        ItemSlot *item = work->data->items[i + work->list[7]->top];

        if (item) {
            if (sub_0205f8fc(work->data->mon->id, item->id)) {
                list.grey[i] = 0;
            } else {
                list.grey[i] = 1;
            }
        }
    }
    work->handle68 = sub_0205fb14(&list);
    work->handle6C[3] = sub_0202a7c4(0x30, sel->row, func_ov07_02299EFC);
    win = sub_0204fbdc(work->unk82);
    for (i = 0; i < 6; i++) {
        ItemSlot *item = work->data->items[i + work->list[7]->top];
        s32 icon;

        if (work->data->icons[i] == -1) {
            work->data->icons[i] =
                sub_0207a944(0x200, win->x * 8 + 6, i * 0x10 + win->y * 8 + 8, 11, 0);
        }
        if (item) {
            if (item->owner != 0 && item->owner != -1) {
                icon = 3;
            } else {
                icon = sub_0206ea90(item->kind);
            }
        } else {
            icon = 6;
        }
        sub_0207c034(work->data->icons[i], icon, -1);
        if (work->data->ids[sel->top + i] == -1) {
            sub_0207c21c(work->data->icons[i], 0x10);
        }
    }
    for (i = 0; i < sel->visible; i++) {
        sub_0202b93c(data_022A4548[i * 4], data_022A4548[i * 4 + 1], data_022A4548[i * 4 + 2],
                     data_022A4548[i * 4 + 3], 0, work->handle6C[3]);
    }
    sub_0204c8ac(work->list[7]->row + 0x31, 1, 8);
    if (work->data->items[work->list[7]->row + work->list[7]->top]) {
        sub_0206ebf4(0, work->data->items[work->list[7]->row + work->list[7]->top]->kind);
    } else {
        sub_0206ebf4(0, 0xffff);
    }
}

/* 0x02299DF4 */
void func_ov07_02299DF4(Ov07Menu *o)
{
    s32 i;
    Ov07Window *p;

    i = 0;
    do {
        if (o->data->icons[i] != -1) {
            sub_0207ac54(o->data->icons[i]);
            o->data->icons[i] = -1;
        }
        i = i + 1;
    } while (i < 6);
    if (o->handle4C[0] != -1) {
        sub_0207765c(o->handle4C[0]);
        o->handle4C[0] = -1;
        sub_0207ac54(o->data->barSprite);
        o->data->barSprite = -1;
    }
    sub_0205fc44(o->handle68);
    o->handle68 = -1;
    if (o->handle6C[3] != -1) {
        sub_0202b404(o->handle6C[3]);
        o->handle6C[3] = -1;
    }
    sub_0204c8ac(0x31, 6, 0);
    p = sub_0204fbdc(o->unk82);
    sub_0204fe74(o->unk82, 0, 0, p->w, p->h, 0);
    sub_0204ff40(o->unk82);
}

/* 0x02299EDC */
void func_ov07_02299EDC(Ov07Menu *o)
{
    sub_0202b7b8(o->handle6C[3]);
}

/* 0x02299EEC */
void func_ov07_02299EEC(Ov07Menu *o)
{
    sub_0202b7d4(o->handle6C[3]);
}

/* Item list window callback: scrolling, cursor, icon refresh, accept / cancel. */
/* 0x02299EFC */
void func_ov07_02299EFC(s32 button, s32 unused, void *task)
{
    Ov07Menu *work = sub_02082478(data_022A4828.id);
    s32 changed = 0;
    s32 buttons = sub_020824b8(task);
    Ov07Window *win;
    s32 i;

    sub_0208118c();
    sub_0208119c();
    if (work->handle4C[0] != -1) {
        work->list[7]->top = sub_020778ac(work->handle4C[0]);
        switch (work->list[7]->row) {
        case 0:
            if (work->list[7]->top > 0 && (sub_02080aec() & 0x40)
                && sub_02073428(data_022A4548, work->list[7]->visible) != 1) {
                work->list[7]->top--;
                sub_0204bfa4(changed);
                sub_020778c4(work->handle4C[0], work->list[7]->top);
                changed = 1;
            }
            break;
        case 5:
            if (work->list[7]->top < work->list[7]->topMax && (sub_02080aec() & 0x80)
                && sub_02073428(data_022A4548, work->list[7]->visible) != 1) {
                work->list[7]->top++;
                sub_0204bfa4(changed);
                sub_020778c4(work->handle4C[0], work->list[7]->top);
                changed = 1;
            }
            break;
        }
        if (sub_02080aec() & 0x20) {
            if (work->list[7]->top > 0) {
                work->list[7]->top -= 5;
                if (work->list[7]->top <= 0) {
                    work->list[7]->top = 0;
                }
                sub_0204bfa4(0);
                sub_020778c4(work->handle4C[0], work->list[7]->top);
                changed = 1;
            }
        } else if (sub_02080aec() & 0x10) {
            if (work->list[7]->top < work->list[7]->topMax) {
                work->list[7]->top += 5;
                if (work->list[7]->top >= work->list[7]->topMax) {
                    work->list[7]->top = work->list[7]->topMax;
                }
                sub_0204bfa4(0);
                sub_020778c4(work->handle4C[0], work->list[7]->top);
                changed = 1;
            }
        }
    }
    if (button != -1 && work->list[7]->row != button) {
        work->list[7]->row = button;
        changed = 1;
    }
    if (work->list[7]->prevTop != work->list[7]->top) {
        for (i = 0; i < 6; i++) {
            ItemSlot *item = work->data->items[i + work->list[7]->top];

            if (item) {
                if (sub_0205f8fc(work->data->mon->id, item->id)) {
                    sub_0205ffd0(work->handle68, i, 0);
                } else {
                    sub_0205ffd0(work->handle68, i, 1);
                }
            }
        }
        sub_0205ffa0(work->handle68, work->list[7]->top);
        sub_0205ffb8(work->handle68);
        work->list[7]->prevTop = work->list[7]->top;
        changed = 1;
    }
    if (changed == 1) {
        ItemSlot *item = work->data->items[work->list[7]->row + work->list[7]->top];

        if (item) {
            sub_0206ebf4(0, item->kind);
        } else {
            sub_0206ebf4(0, 0xffff);
        }
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(work->list[7]->row + 0x31, 1, 8);
    }
    win = sub_0204fbdc(work->unk82);
    for (i = 0; i < 6; i++) {
        if (work->data->icons[i] != -1) {
            Ov07Sprite *sprite = sub_0207c2f4(work->data->icons[i]);
            ItemSlot *item = work->data->items[i + work->list[7]->top];

            sprite->x = win->x * 8 + 6;
            sprite->y = i * 0x10 + win->y * 8 + 8;
            if (item) {
                if (item->owner != 0 && item->owner != -1) {
                    sub_0207c034(work->data->icons[i], 3, -1);
                } else {
                    sub_0207c034(work->data->icons[i], sub_0206ea90(item->kind), -1);
                }
            } else {
                sub_0207c034(work->data->icons[i], 6, -1);
            }
        }
    }
    if (work->list[7]->count != 0 && ((sub_02080abc() & 1) || sub_0202b828(buttons))) {
        sub_0204bfa4(1);
        func_ov07_02299EDC(work);
        sub_020677e0();
        work->state = 0x140;
    } else if ((sub_02080abc() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10)) {
        sub_0204bfa4(3);
        work->state = 0xcf7;
    }
}

/* 0x0229A39C */
void func_ov07_0229A39C(Ov07Menu *o)
{
    Ov07List *ids;
    s32 i;
    Ov07Sprite *sp;
    s32 id;

    ids = o->list[7];
    id = ids->row;
    if (id == 5) {
        o->data->sprite33C = sub_0207a944(0x206, data_022A4548[id * 4], data_022A4548[id * 4 + 1] + 0x10, 7, 0);
        sp = sub_0207c2f4(o->data->sprite33C);
        sub_0207c034(o->data->sprite33C, 3, -1);
    } else {
        o->data->sprite33C = sub_0207a944(0x206, data_022A4548[id * 4], data_022A4548[id * 4 + 1], 7, 0);
        sp = sub_0207c2f4(o->data->sprite33C);
    }
    o->list[5]->unkA = 0;
    o->list[5]->row = o->list[5]->unkA;
    o->handle4C[5] = sub_0202a7c4(0x30, o->list[5]->row, func_ov07_0229A580);
    if (ids->row == 5) {
        for (i = 0; i < 3; i++) {
            sub_0202b93c(sp->x, sp->y + i * 0x10 - 0x38, 0x50, 0x10, 0, o->handle4C[5]);
        }
    } else {
        for (i = 0; i < 3; i++) {
            sub_0202b93c(sp->x, sp->y + i * 0x10 + 0x18, 0x50, 0x10, 0, o->handle4C[5]);
        }
    }
}

/* 0x0229A54C */
void func_ov07_0229A54C(Ov07Menu *o)
{
    sub_0207ac54(o->data->sprite33C);
    if (o->handle4C[5] == -1) {
        return;
    }
    sub_0202b404(o->handle4C[5]);
    o->handle4C[5] = -1;
}

/* 0x0229A580 */
void func_ov07_0229A580(s32 a, s32 b, void *c)
{
    s32 changed;
    s32 h;
    Ov07List *p44;
    Ov07Menu *o;
    Ov07List *s;
    ItemSlot *e;

    o = sub_02082478(data_022A4828.id);
    p44 = o->list[7];
    changed = 0;
    h = sub_020824b8(c);
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        s = o->list[5];
        if (s->row != a) {
            changed = 1;
            s->row = a;
        }
    }
    if (changed == 1) {
        if (p44->row == 5) {
            sub_0207c034(o->data->sprite33C, o->list[5]->row + 3, -1);
        } else {
            sub_0207c034(o->data->sprite33C, o->list[5]->row, -1);
        }
    }
    if ((sub_02080abc() & 1) || sub_0202b828(h) != 0) {
        switch (o->list[5]->row) {
        case 0:
            e = o->data->items[o->list[7]->row + o->list[7]->top];
            if (e == 0) {
                return;
            }
            if (sub_0205f820(o->data->mon->id, e->id, o->list[6]->row) != 0) {
                sub_0204bfa4(1);
                sub_020677e0();
                o->state = 0x528;
            } else {
                sub_0204bfa4(4);
            }
            return;
        case 1:
            e = o->data->items[o->list[7]->row + o->list[7]->top];
            if (e == 0) {
                return;
            }
            if (!(e->owner != 0 && e->owner != -1)) {
                sub_0204bfa4(1);
                sub_020677e0();
                o->state = 0x910;
            } else {
                sub_0204bfa4(4);
            }
            return;
        case 2:
            sub_0204bfa4(3);
            sub_020677e0();
            o->state = 0xcf8;
            return;
        }
    } else {
        if ((sub_02080abc() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            sub_0204bfa4(3);
            o->state = 0x2468;
        }
    }
}

/* 0x0229A780 */
void func_ov07_0229A780(Ov07Menu *o)
{
    s32 i;
    s32 k;

    o->data->sprite344 = sub_0207a944(0x207, 0, 0, 10, 0);
    sub_0207d320(o->data->sprite344, 0x3f);
    o->list[8]->row = 0;
    o->handle64 = sub_0202a7c4(0x30, o->list[8]->row, func_ov07_0229A870);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A4760[k], data_022A4760[k + 1], data_022A4760[k + 2], data_022A4760[k + 3], 0,
                     o->handle64);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
}

/* 0x0229A83C */
void func_ov07_0229A83C(Ov07Menu *o)
{
    sub_0207ac54(o->data->sprite344);
    if (o->handle64 == -1) {
        return;
    }
    sub_0202b404(o->handle64);
    o->handle64 = -1;
}

/* 0x0229A870 */
void func_ov07_0229A870(s32 a, s32 b, void *c)
{
    s32 r;
    Ov07Menu *o;
    s32 changed;
    s16 s;

    o = sub_02082478(data_022A4828.id);
    changed = 0;
    r = sub_020824b8(c);

    if (a != -1) {
        if (o->list[8]->row != a) {
            changed = 1;
            o->list[8]->row = a;
        }
    }
    if (changed == 1) {
        sub_0207c034(o->data->sprite344, o->list[8]->row, -1);
    }
    if ((sub_02080abc() & 1) == 0 && sub_0202b828(r) == 0) {
        return;
    }
    sub_0204bfa4(1);
    s = o->list[8]->row;
    switch (s) {
    case 0:
        func_ov07_0229A83C(o);
        o->state = o->state + 1;
        break;
    case 1:
        func_ov07_0229A83C(o);
        o->state = o->state + 2;
        break;
    }
}

/* 0x0229A94C */
void func_ov07_0229A94C(void)
{
    Ov07Menu *root;
    Ov07Chars *chars;
    Ov07Palette *pal;

    root = sub_02082478(data_022A4828.id);
    {
        Ov07VramCopy d = {0};

        chars = root->data->gfx[3].chars;
        d.src = chars->data;
        d.dest = (u8 *)sub_0200238c() + 0x3000;
        d.size = chars->size;
        if (d.size >= 0x1000) {
            d.size = 0x1000;
        }
        sub_02049f5c(&d);
    }
    pal = root->data->gfx[3].palette;
    sub_0204cba0(0x60, (u16)(sub_0207e2e4(root->data->gfx[3].paletteFile, pal) >> 1), pal->raw);
}

/* 0x0229A9F4 */
void func_ov07_0229A9F4(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f)
{
    Ov07ScreenCopy x;
    u8 arr[5];
    s32 i;
    s32 k;
    u8 *q;
    Ov07Screen *r;
    Ov07Menu *o;
    u8 *q2;
    s32 j;

    o = sub_02082478(data_022A4828.id);
    i = 0;
    arr[3] = d;
    arr[4] = e;
    arr[0] = a;
    arr[1] = b;
    arr[2] = c;
    __builtin__clear(&x, sizeof(x));
    r = o->data->gfx[3].screen;
    x.bg = 3;
    x.unk2 = 0x180;
    x.unk4 = 6;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    if (f == 0) {
        q = arr;
        k = 0;
        for (; i < 5; i++) {
            x.x = data_022A44D8[k];
            x.y = data_022A44D8[k + 1];
            x.srcX = 0;
            x.srcY = 0;
            x.width = 6;
            x.height = 8;
            if (*q != 0) x.src = r->data; else x.src = 0;
            sub_0204a3a4(&x);
            k += 2;
            q++;
        }
        return;
    }
    q2 = arr + 1;
    for (j = 1; j < 4; j++) {
        const s16 *u = data_022A44D8 + (j - 1) * 2;
        x.x = u[10];
        x.y = u[11];
        x.srcX = 0;
        x.srcY = 0;
        x.width = 6;
        x.height = 8;
        if (*q2 != 0) x.src = r->data; else x.src = 0;
        sub_0204a3a4(&x);
        q2++;
    }
}

/* 0x0229AB80 */
void func_ov07_0229AB80(Ov07Menu *o)
{
    s32 id;
    Ov07Pos *s;

    if (o->unk86 != 0) {
        func_021FD8BC(0, 0x10, 0x40);
        return;
    }
    if (o->unk85 == 1) {
        o->unk85 = 0;
        if (o->data->mon != 0) {
            id = sub_020306dc(o->data->mon->species);
            s = sub_0208020c(id);
            sub_021fc7d0(id, s->x + 0xb8, s->y + s->y / 2 + 0xa8, 0, 0, 0, 0, 0, 0x40);
            sub_021fd8f4(0, 0x10, 0x40);
            sub_021fec18(0, 3, 0x40);
        }
    }
    if (o->data->mon != 0) {
        sub_021fd8f4(0, 0x10, 0x40);
        return;
    }
    func_021FD8BC(0, 0x10, 0x40);
}

/* 0x0229AC84 */
void func_ov07_0229AC84(void)
{
    Ov07Menu *r;
    if (data_022A4828.menu == 0) {
        return;
    }
    r = sub_02082478(data_022A4828.id);
    r->unk85 = 1;
}

/* 0x0229ACB0 */
void func_ov07_0229ACB0(void)
{
    Ov07Menu *r;
    if (data_022A4828.menu == 0) {
        return;
    }
    r = sub_02082478(data_022A4828.id);
    r->unk86 = 1;
}

/* 0x0229ACDC */
void func_ov07_0229ACDC(void)
{
    Ov07Menu *r;
    if (data_022A4828.menu == 0) {
        return;
    }
    r = sub_02082478(data_022A4828.id);
    r->unk86 = 0;
}
