/* Overlay 7, the Digimon guide, one source file, made by hand from the slice
 * party_windows_022a2f40.c (rs2) and src\ov07\func_<ADDR>.c: 101 functions 0x0229DC28-0x022A42C4, in ROM order.
 *   .rodata 0x022A4668-0x022A474C  touch areas (x, y, width, height), sprites of the menu, places of the list rows
 *   .bss    0x022A4880-0x022A4CA0   sorted by size: 6 halfwords, 5 words, then the arrays
 * Evidence that the .bss is one file: every variable of it is reached from 0x022A4880 (0x022A4980 and 0x022A4A80 are that
 * start + 0x100 and + 0x200, for the short offsets of the halfword loads).
 * No flags: with -ipa file the unread tables fall away and the variables stand in another order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_d.h"
#include "shared/heap.h"
#include "shared/ov07.h"
#include "shared/arm9_tables.h"

/* copy of a species record, 0x44 bytes (02032BA4) */
typedef struct Entry {
    u16 id;             /* 0x00 */
    u8 pad2;
    u8 b3;              /* 0x03: sort key of the third list */
    u8 pad4[0x35];
    u8 b39;             /* 0x39: number of a text of 020F0DAC; above 0x14 the icon is 0x191 */
    u8 pad3a;
    u8 b3b;             /* 0x3b: not 0 = stands in the guide */
    u8 pad3c[8];
} Entry;

typedef struct GuideData {
    u16 lists[5][932];  /* 0x0000: species numbers, 0xfffe = unknown, 0xffff = empty */
    Entry entries[932]; /* 0x2468: 0x1f5 are filled */
    s16 wait;           /* 0x11bf8 */
    u8 pad11bfa[2];
} GuideData;

/* the task */
typedef struct Guide {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[4];
    u16 h18;
    u8 pad1a[2];
    GuideData *data;    /* 0x1c */
    u16 state;          /* 0x20 */
    u8 pad22[2];
    s32 knob;           /* 0x24: sprite of the scroll bar */
    s32 scrollBar;      /* 0x28 */
    s32 list;           /* 0x2c */
    s32 rowTouch;       /* 0x30: this one and the next five: touch areas, -1 = none */
    s32 stepTouch;      /* 0x34 */
    s32 pageTouch;      /* 0x38 */
    s32 menuTouch;      /* 0x3c */
    s32 arrowTouch;     /* 0x40 */
    s32 modelTouch;     /* 0x44 */
    s32 dial;           /* 0x48 */
    s32 ring[4];        /* 0x4c: sprites */
    s16 angle;          /* 0x5c */
    u8 win5e;           /* 0x5e: this one and the next four: windows, 0xff = none */
    u8 win5f;
    u8 win60;
    u8 win61;
    u8 win62;
    s8 row;             /* 0x63 */
    s8 rows;            /* 0x64 */
    u8 pad65;
    s16 top;            /* 0x66 */
    s16 lastTop;        /* 0x68 */
    s16 topMax;         /* 0x6a */
    s16 choice;         /* 0x6c */
    s16 page;           /* 0x6e */
    u16 **names;        /* 0x70 */
    u16 *numbers;       /* 0x74 */
    s16 tab;            /* 0x78 */
    u8 redraw;          /* 0x7a */
    u8 turn;            /* 0x7b */
    u16 visitor;        /* 0x7c: state of 022A0014 */
    s16 slide;          /* 0x7e */
    s16 h80;
    s16 h82;
    u8 pad84[4];
    s16 faded;          /* 0x88 */
} Guide;

/* task of a set of touch areas (0202A7C4) */
typedef struct Menu {
    u8 pad0[0x50];
    s16 count;          /* 0x50 */
    s16 delay;          /* 0x52 */
    u8 pad54[6];
    s16 glow;           /* 0x5a */
    s16 glowStep;       /* 0x5c */
    s16 locked;         /* 0x5e */
} Menu;

typedef struct Window {
    s32 id;             /* 0x00 */
    s16 h4;             /* 0x04 */
    u8 pad6[4];
    s16 firstTile;      /* 0x0a */
    s16 color;          /* 0x0c */
    u8 pade[4];
    s16 width;          /* 0x12 */
    s16 height;         /* 0x14 */
    u8 pad16[6];
    void *tiles;        /* 0x1c */
    void *map;          /* 0x20 */
    s32 w24;
} Window;

/* DWDS struct VramCopy */
typedef struct {
    u16 flags;
    void *src;
    void *dest;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 size;
} VramCopy;

/* DWDS struct ScreenCopy */
typedef struct {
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
} ScreenCopy;

typedef struct {
    u8 pad0[0xc];
    void *raw;
} Palette;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen;

/* DWDS struct BgGraphics */
typedef struct {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    Palette *palette;
    Chars *chars;
    Screen *screen;
} BgGraphics;

/* record of a sprite, 0x58 bytes */
typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x18];
    u16 id;             /* 0x20: also in the record of 021FD930 */
} Sprite;

/* place of a species' picture (0208020C) */
typedef struct {
    u8 pad0[2];
    s16 x;
    s16 y;
} Offset;

/* block for 0204F510 */
typedef struct {
    u16 f00;
    u8 pad02[2];
    s32 f04;
    s32 f08;
    u8 f0c;
    u8 pad0d[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2a[2];
    s32 f2c;
} PanelSetup;

/* record of 0204FBDC */
typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
} Panel;

/* request of 02067FA8 */
typedef struct {
    u8 id;
    u8 b1;
} PanelFx;

typedef struct {
    u8 pad0[0x1e];
    u8 b1e;
    u8 b1f;
    u8 pad20[0x16];
    s16 step;           /* 0x36 */
} Dial;

typedef struct {
    s16 a, b, c, d, e, f, g;
} DialSetup;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u8 pad0e[2];
    s32 f10;
    s16 f14;
    s16 f16;
} ScrollSetup;

typedef struct ListSetup {
    u16 **names;        /* 0x00 */
    u16 *ids;           /* 0x04 */
    u8 unk8;
    u8 unk9;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 visible;        /* 0x10 */
    s16 count;          /* 0x12 */
    const s16 *places;  /* 0x14 */
    s16 unk18;
    s16 unk1A;
    s16 top;            /* 0x1C */
    Window *text;       /* 0x20 */
    u8 win;             /* 0x24 */
    u8 grey[8];         /* 0x25 */
} ListSetup;

/* The compiler sorts all variables of the file by size with an unstable sort, so the order of the definitions decides the
   places of those of equal size. The order here gives the ROM's places; others do too, so the original's is
   UNDECIDABLE. */

/* No code reads the first four tables (0x022A4668-0x022A468A). Evidence that they stand in this file: their sizes run up
   again after the previous file's last table, the first one holds the four numbers 022A29A0 uses, and only with them does
   data_022A468A stand 2 bytes after a word. UNDECIDABLE: where one ends and the next begins, because nothing
   reads them. */
/* x, y, width, height of each touch area */
static const s16 data_022A4668[4] = {32, 8, 82, 128};    /* the picture */
static const s16 data_022A4670[4] = {4, 8, 4, 8};
static const s16 data_022A4678[4] = {3, 3, 7, 7};
static const s16 data_022A4680[5] = {0, 4, 8, 12, 16};
static const s16 data_022A46AC[8] = {0, 78, 32, 32, 114, 92, 32, 32};
static const s16 data_022A46BC[8] = {232, 16, 24, 16, 232, 136, 24, 16};
static const s16 data_022A468A[8] = {168, 0, 16, 16, 168, 144, 16, 16};
static const s32 data_022A469C[4] = {6, 7, 8, 9};    /* sprites of the menu */
static const s16 data_022A46CC[16] = {2, 1, 2, 3, 2, 5, 2, 7, 2, 9, 2, 11, 2, 13, 2, 15};    /* x, y of each row of the list */
static const s16 data_022A46EC[16] = {
    152, 64, 88, 16, 152, 80, 88, 16,
    152, 96, 88, 16, 152, 112, 88, 16,
};
static const s16 data_022A470C[32] = {
    128, 16, 96, 16, 128, 32, 96, 16,
    128, 48, 96, 16, 128, 64, 96, 16,
    128, 80, 96, 16, 128, 96, 96, 16,
    128, 112, 96, 16, 128, 128, 96, 16,
};

static s16 *data_022A4920[8] = { 0 };       /* the values that move */
static u16 data_022A4940[2][8] = { 0 };     /* texts of two numbers */
static s32 data_022A4960[8] = { 0 };        /* sprite of each row */
static Window sWin_022A4980 = { 0 };
static Window sWin_022A49A8 = { 0 };
static Window sWin_022A49D0 = { 0 };
static Window sWin_022A49F8 = { 0 };
static Window sWin_022A4A20 = { 0 };
static Window sWin_022A4A48 = { 0 };
static Window sWin_022A4A70 = { 0 };
static Window sWin_022A4A98 = { 0 };
static s32 data_022A48C0[6] = { 0 };
static BgGraphics data_022A48D8 = { 0 };    /* the turning picture */
static BgGraphics data_022A48F0 = { 0 };    /* background */
static BgGraphics data_022A4908 = { 0 };    /* frame */
static Window data_022A4B60[8] = { 0 };     /* rows of the list */
static Window data_022A4AC0[4] = { 0 };
static s16 data_022A4880 = 0;               /* 4880, 4884: place of the turning picture */
static s16 data_022A4882 = 0;               /* 4882, 4886: place of the species' picture */
static s16 data_022A488A = 0;               /* 488A, 4888: place of the background */
static s16 data_022A4884 = 0;
static s16 data_022A4886 = 0;
static s16 data_022A4888 = 0;
static s32 data_022A488C = 0;               /* icon */
static u16 *data_022A4890 = 0;              /* the list of the current tab */
static Guide *data_022A4894 = 0;
static s32 data_022A4898 = 0;               /* colour effect, upper screen */
static s32 data_022A489C = 0;               /* colour effect, lower screen */
static s16 data_022A48A0[8] = { 0 };        /* steps of the values that move */
static s16 data_022A48B0[8] = { 0 };        /* their targets */

void func_ov07_0229DC48(Guide *o);
void func_ov07_0229E3C8(void);
void func_ov07_0229E688(Guide *o);
void func_ov07_0229E88C(void);
void func_ov07_0229F5C8(Guide *o);
void func_ov07_0229F820(Guide *o);
void func_ov07_0229FD44(void);
void func_ov07_0229FD60(Guide *o);
void func_ov07_0229FEAC(void);
void func_ov07_0229FFD8(void);
void func_ov07_0229FFF4(void);
void func_ov07_022A0014(Guide *o);
void func_ov07_022A0210(Guide *o);
void func_ov07_022A02C0(void);
void func_ov07_022A0378(void);
void func_ov07_022A04C0(void);
void func_ov07_022A076C(void);
void func_ov07_022A0814(void);
void func_ov07_022A0874(void);
void func_ov07_022A0920(void);
void func_ov07_022A0A40(Guide *o);
void func_ov07_022A0AD0(void);
void func_ov07_022A0AF4(void);
void func_ov07_022A0AF8(void);
void func_ov07_022A0B1C(void);
void func_ov07_022A0B80(Guide *o);
void func_ov07_022A0BEC(Guide *o);
BOOL func_ov07_022A0C10(Guide *o);
BOOL func_ov07_022A0C60(Guide *o);
void func_ov07_022A0CB0(Guide *o);
void func_ov07_022A0D24(Guide *o);
BOOL func_ov07_022A0D48(Guide *o);
void func_ov07_022A0D98(Guide *o);
void func_ov07_022A0E10(Guide *o);
BOOL func_ov07_022A0E34(Guide *o);
void func_ov07_022A0E84(Guide *o);
BOOL func_ov07_022A0EFC(Guide *o);
void func_ov07_022A0F4C(Guide *o);
s32 func_ov07_022A0FC4(Guide *o);
void func_ov07_022A1034(Guide *o);
void func_ov07_022A1070(Guide *o);
void func_ov07_022A10C4(Guide *o);
void func_ov07_022A10E0(Guide *o);
void func_ov07_022A1170(Guide *o);
void func_ov07_022A1194(Guide *o);
void func_ov07_022A1598(Guide *o);
void func_ov07_022A15E0(Guide *o);
void func_ov07_022A166C(Guide *o);
void func_ov07_022A1694(s32 hit, s32 b, Menu *menu);
void func_ov07_022A18A8(Guide *o);
void func_ov07_022A198C(Guide *o);
void func_ov07_022A19C4(s32 hit, s32 b, Menu *menu);
void func_ov07_022A1AF8(Guide *o);
void func_ov07_022A1B9C(Guide *o);
void func_ov07_022A1BC4(s32 hit, s32 b, Menu *menu);
void func_ov07_022A2068(Guide *o);
void func_ov07_022A2118(Guide *o);
void func_ov07_022A2140(s32 hit, s32 b, Menu *menu);
void func_ov07_022A237C(Guide *o);
void func_ov07_022A24AC(Guide *o);
void func_ov07_022A24E4(s32 hit, s32 b, Menu *menu);
void func_ov07_022A29A0(Guide *o);
void func_ov07_022A2A04(Guide *o);
void func_ov07_022A2A40(s32 hit, s32 b, Menu *menu);
s32 func_ov07_022A2AA4(const s16 *areas, s32 count);
s16 func_ov07_022A2B54(void);
void func_ov07_022A2B94(u16 *out);
void func_ov07_022A2C18(u16 *out);
void func_ov07_022A2CB4(u16 *out);
void func_ov07_022A2D70(u16 *out);
void func_ov07_022A2E34(u16 *out);
Entry *func_ov07_022A2E4C(s32 i);
void func_ov07_022A2E70(Guide *o);
void func_ov07_022A2EC0(void);
void func_ov07_022A2F28(void);
void func_ov07_022A2F40(Guide *o);
void func_ov07_022A30C4(void);
void func_ov07_022A3114(Guide *o);
void func_ov07_022A3298(void);
void func_ov07_022A32E8(void);
void func_ov07_022A32F4(void);
void func_ov07_022A3300(Guide *o);
void func_ov07_022A349C(void);
void func_ov07_022A34EC(Guide *o);
void func_ov07_022A3678(void);
void func_ov07_022A36C8(Guide *o);
void func_ov07_022A36E8(void);
void func_ov07_022A3744(Guide *o);
void func_ov07_022A3950(void);
void func_ov07_022A3A70(void);
void func_ov07_022A3B10(void);
void func_ov07_022A3B38(void);
void func_ov07_022A3D04(void);
void func_ov07_022A3D78(void);
void func_ov07_022A3DEC(Guide *o);
u8 func_ov07_022A3EE4(void);
void func_ov07_022A4018(s32 i, s16 *value, s16 target, s16 step);
s32 func_ov07_022A4048(s32 i);
void func_ov07_022A40F0(u16 no, s16 x, s16 y, s16 tile, u8 win);

u8 func_ov07_0229DC28(void)
{
    return data_022A4894 == 0;
}

#define FREE(f) do { \
    void *v = o->f; \
    if (v != 0) { \
        if (v != 0) sub_020807cc(); \
        sub_020c6d28(g_0218EA0C, v); \
        o->f = 0; \
    } \
} while (0)
#define CLOSE(f) do { \
    if (o->f != 0xff) { \
        sub_0204f99c(o->f); \
        o->f = 0xff; \
    } \
} while (0)
#define END(f) do { \
    if (o->f != -1) { \
        sub_0202b404(o->f); \
        o->f = -1; \
    } \
} while (0)

void func_ov07_0229DC48(Guide *o)
{
    GuideData *v = o->data;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    o->data = 0;
    FREE(names);
    FREE(numbers);
    sub_0204d444(data_022A489C);
    sub_0204d430(data_022A4898);
    sub_0207ac0c();
    sub_0207ac30();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    sub_02061c88();
    sub_02060524();
    func_ov07_022A1170(o);
    func_ov07_022A0378();
    func_ov07_022A0874();
    func_ov07_022A0AD0();
    func_ov07_022A10C4(o);
    CLOSE(win5e);
    CLOSE(win5f);
    CLOSE(win61);
    CLOSE(win62);
    CLOSE(win60);
    END(pageTouch);
    END(stepTouch);
    END(rowTouch);
    END(menuTouch);
    END(arrowTouch);
    END(modelTouch);
    func_ov07_022A1598(o);
    func_ov07_022A30C4();
    func_ov07_022A3298();
    func_ov07_022A32F4();
    func_ov07_022A349C();
    func_ov07_022A3678();
    func_ov07_022A36E8();
    func_ov07_022A3950();
    sub_0204f4dc();
}

/* align below 0 = from the end of the heap */
static inline void *Alloc(u32 size, s32 align)
{
    void *p = sub_020c6d68(g_0218EA0C, size, align);

    if (p) {
        sub_020807b4();
    }
    if (sub_0202a5f4()) {
        u32 used = sub_020807f4();

        g_0218EA10 = (used > g_0218EA10) ? used : g_0218EA10;
    }
    return p;
}

void func_ov07_0229DE7C(void)
{
    Guide *work;
    GuideData *data;

    sub_0202a610(2);
    sub_0202a610(4);

    __clear(data_022A48C0, sizeof(data_022A48C0));
    data_022A488C = -1;
    __clear(data_022A4AC0, sizeof(data_022A4AC0));
    __clear(&sWin_022A4A20, sizeof(sWin_022A4A20));
    __clear(&sWin_022A49F8, sizeof(sWin_022A49F8));
    __clear(&sWin_022A49D0, sizeof(sWin_022A49D0));
    __clear(&sWin_022A49A8, sizeof(sWin_022A49A8));
    __clear(&sWin_022A4A98, sizeof(sWin_022A4A98));
    __clear(&sWin_022A4A48, sizeof(sWin_022A4A48));
    __clear(data_022A4B60, sizeof(data_022A4B60));

    sub_0202eb88(8);
    sub_02060494(0x40);
    sub_021fc63c(0x200, -1);
    sub_021fc63c(-1, 0x200);

    work = sub_02082320(func_ov07_0229E88C, 0x11D);
    data_022A4894 = work;
    work->w10 = 0;
    work->faded = 0;

    data = Alloc(0x11BFC, 4);
    work->data = data;
    sub_0201a154(data, 0, 0x11BFC);

    func_ov07_022A2E70(work);
    data_022A4890 = work->data->lists[0];
    func_ov07_022A2B94(work->data->lists[0]);
    func_ov07_022A2C18(work->data->lists[1]);
    func_ov07_022A2CB4(work->data->lists[2]);
    func_ov07_022A2D70(work->data->lists[3]);
    func_ov07_022A2E34(work->data->lists[4]);

    work->dial = -1;
    work->angle = 0;
    work->win5e = 0xFF;
    work->row = 0;
    work->rows = 8;
    work->top = 0;
    work->lastTop = -1;
    work->topMax = 0x1F5 - work->rows;
    work->redraw = 0;
    work->visitor = 0;
    work->tab = 0;
    work->turn = 0;
    work->slide = 0;
    work->h82 = sub_02033064();
    work->h80 = sub_02033124();

    work->scrollBar = -1;
    work->list = -1;
    work->rowTouch = -1;
    work->stepTouch = -1;
    work->pageTouch = -1;
    work->menuTouch = -1;
    work->arrowTouch = -1;
    work->modelTouch = -1;
    work->dial = -1;
    work->win5e = 0xFF;
    work->win5f = 0xFF;
    work->win61 = 0xFF;
    work->win62 = 0xFF;
    work->win60 = 0xFF;
    work->names = 0;
    work->numbers = 0;

    func_ov07_022A02C0();
    func_ov07_022A04C0();

    data_022A4882 = 0;
    data_022A4886 = 0;
    data_022A488A = 0;
    data_022A4888 = 0;
    data_022A4880 = 0;
    data_022A4884 = 0;

    func_ov07_022A2EC0();
    func_ov07_022A0814();
    func_ov07_022A0920();

    data_022A4880 = -0xD0;
    sub_0205b154(-0xD0, data_022A4884);

    sub_0207a6a4(0x18A, 0xA4, 0xB0, 0xC, 0, 0x10);
    sub_0207d260(0x10, 0);
    sub_0207a6a4(0x1E8, 0, 0, 0, 0, 0);
    sub_0207a7f0(0x1E8, 0, 0x120, 0, 0, 0);
    sub_0207a6a4(0x247, 0x48, -0x90, 5, 0, 5);
    sub_0207d260(5, 1);
    sub_0207a7f0(0x247, 0x48, 0x90, 1, 0, 1);
    sub_0207d298(5, 0);

    work->ring[0] = sub_0207a944(0x241, 0, 0, 2, 0);
    work->ring[1] = sub_0207a944(0x242, 0, 0, 2, 0);
    work->ring[2] = sub_0207a944(0x243, 0, 0, 2, 0);
    work->ring[3] = sub_0207a944(0x244, 0, 0, 2, 0);

    sub_0207a6a4(0x246, 0x4E, 0x5C, 7, 0, 0xA);
    sub_0207a6a4(0x245, 0x44, 0x3A, 8, 0, 0xB);
    sub_0207c21c(0xB, 0x10);
    sub_0207d260(0xB, 1);
    func_ov07_022A3B38();
    sub_0207a6a4(0x16C, 0xC, 0xA8, 0xA, 0, 0xE);
    sub_0207a6a4(0x16D, 0x44, 0xA8, 0xA, 0, 0x11);
    sub_0204c19c();
    sub_0204c1b4();
}

void func_ov07_0229E3C8(void)
{
    Guide *p;
    Sprite *s;

    sub_0202eb88(8);
    sub_021fc63c(0x200, -1);
    sub_021fc63c(-1, 0x200);
    sub_02060494(0x40);
    p = data_022A4894;
    func_ov07_022A02C0();
    func_ov07_022A04C0();
    func_ov07_022A2EC0();
    func_ov07_022A0814();
    func_ov07_022A0920();
    data_022A4880 = -0xd0;
    sub_0205b154(-0xd0, data_022A4884);
    sub_0207a6a4(0x18a, 0xa4, 0xb0, 0xc, 0, 0x10);
    sub_0207d260(0x10, 0);
    sub_0207a6a4(0x1e8, 0, 0, 0, 0, 0);
    sub_0207a7f0(0x1e8, 0, 0x120, 0, 0, 0);
    sub_0207a6a4(0x247, 0x48, -0x90, 5, 0, 5);
    sub_0207d260(5, 1);
    sub_0207a7f0(0x247, data_022A4882 + 0x48, data_022A4886 + 0x90, 1, 0, 1);
    sub_0207d298(5, 0);
    p->ring[0] = sub_0207a944(0x241, 0, 0, 2, 0);
    p->ring[1] = sub_0207a944(0x242, 0, 0, 2, 0);
    p->ring[2] = sub_0207a944(0x243, 0, 0, 2, 0);
    p->ring[3] = sub_0207a944(0x244, 0, 0, 2, 0);
    sub_0207a6a4(0x246, 0x4e, 0x5c, 7, 0, 0xa);
    sub_0207a6a4(0x245, 0x44, 0x3a, 8, 0, 0xb);
    sub_0207c21c(0xb, 0x10);
    sub_0207d260(0xb, 1);
    func_ov07_022A3B38();
    func_ov07_022A3A70();
    s = sub_0207c2f4(6);
    s->x = 0x98;
    s = sub_0207c2f4(7);
    s->x = 0x98;
    s = sub_0207c2f4(8);
    s->x = 0x98;
    s = sub_0207c2f4(9);
    s->x = 0x98;
    sub_0207a6a4(0x16c, 0xc, 0xa8, 0xa, 0, 0xe);
    sub_0207a6a4(0x16d, 0x44, 0xa8, 0xa, 0, 0x11);
    func_ov07_0229FFD8();
    sub_0204c19c();
    sub_0204c1b4();
    p->state = p->state + 1;
}

void func_ov07_0229E688(Guide *o)
{
    FREE(names);
    FREE(numbers);
    sub_0204d444(data_022A489C);
    sub_0204d430(data_022A4898);
    sub_0207ac0c();
    sub_0207ac30();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    sub_02061c88();
    sub_02060524();
    func_ov07_022A0378();
    func_ov07_022A0874();
    func_ov07_022A0AD0();
    func_ov07_022A10C4(o);
    CLOSE(win5e);
    CLOSE(win5f);
    CLOSE(win61);
    CLOSE(win62);
    CLOSE(win60);
    END(pageTouch);
    END(stepTouch);
    END(rowTouch);
    END(menuTouch);
    END(arrowTouch);
    END(modelTouch);
    func_ov07_022A2F28();
    func_ov07_022A30C4();
    func_ov07_022A3298();
    func_ov07_022A32F4();
    func_ov07_022A349C();
    func_ov07_022A3950();
    func_ov07_022A3678();
    func_ov07_022A36E8();
    sub_0204f4dc();
    func_ov07_022A076C();
}

void func_ov07_0229E88C(void)
{
    s32 a;
    Guide *o;
    s32 b;
    s32 c;
    s32 d;
    s16 v;
    Dial *t;
    s32 i;
    s32 no;
    Panel *q;
    PanelFx s1;
    PanelFx s2;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        func_ov07_022A0B80(o);
        func_ov07_022A0CB0(o);
        func_ov07_022A36C8(o);
        func_ov07_022A1194(o);
        func_ov07_022A4018(0, &data_022A4880, -0x60, 6);
        o->slide = 0;
        o->angle -= 0xa0;
        o->state++;
        break;
    case 1:
        if (o->faded == 0) {
            sub_0202e000(0, 0, 4);
            sub_0202e088(0, 0, 4);
            o->faded = 1;
        }
        o->state++;
        break;
    case 2:
        a = func_ov07_022A0C10(o);
        b = func_ov07_022A4048(0);
        c = func_ov07_022A0D48(o);
        if (o->slide > -0x60) {
            o->slide -= 4;
            o->angle -= 4;
            v = o->angle;
            if (v < 0) {
                v += 0x100;
            }
            v %= 0x100;
            sub_0205b1ec(v);
            o->angle = v;
            d = 0;
        } else {
            d = 1;
        }
        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    case 3:
        func_ov07_022A1070(o);
        func_ov07_022A10E0(o);
        func_ov07_022A15E0(o);
        func_ov07_022A18A8(o);
        func_ov07_022A1AF8(o);
        sub_0207c034(0xa, 1, 1);
        sub_0207c284(0xb, 0x10);
        o->state++;
        break;
    case 4:
        o->state = 0xa;
        break;
    case 10:
        t = sub_0207e8e0(o->dial);
        if (t->b1e == 0 && t->b1f == 0 && o->turn == 0) {
            if (sub_02080abc() & 0x200) {
                o->turn = 1;
            } else if (sub_02080abc() & 0x100) {
                o->turn = 2;
            }
        }
        switch (o->turn) {
        case 1:
            if (sub_0208113c() != 0) {
                o->turn = 0;
            } else {
                sub_0207e9d8(o->dial, 4);
                if (sub_0207e8ec(o->dial) % t->step == 0) {
                    o->turn = 0;
                    t->b1f = 1;
                }
            }
            break;
        case 2:
            if (sub_0208113c() != 0) {
                o->turn = 0;
            } else {
                sub_0207e9d8(o->dial, -4);
                if (sub_0207e8ec(o->dial) % t->step == 0) {
                    o->turn = 0;
                    t->b1f = 1;
                }
            }
            break;
        }
        if (t->b1e != 0 || o->turn != 0) {
            sub_0207c034(0xa, 0, 1);
        } else if (t->b1f == 1) {
            if (sub_0207c0bc(0xa) == 0) {
                sub_0207c034(0xa, 1, 1);
            }
        }
        o->angle = sub_0207e8ec(o->dial);
        o->top = sub_020778ac(o->scrollBar);
        sub_0205ffa0(o->list, o->top);
        if (o->top != o->lastTop) {
            o->lastTop = o->top;
            func_ov07_0229FD44();
            for (i = 0; i < 8; i++) {
                if (data_022A4890[o->top + i] == 0xfffe || data_022A4890[o->top + i] == 0xffff || sub_020330f0(data_022A4890[o->top + i]) == 0) {
                    sub_0207c21c(data_022A4960[i], 0x10);
                } else {
                    sub_0207c284(data_022A4960[i], 0x10);
                }
                if (data_022A4890[o->top + i] != 0xfffe && data_022A4890[o->top + i] != 0xffff) {
                    if (o->tab == 0) {
                        no = o->top + i;
                    } else if (o->tab == 1 || o->tab == 2 || o->tab == 3) {
                        for (no = 0; no < 501; no++) {
                            if (o->data->lists[0][no] == data_022A4890[o->top + i]) {
                                break;
                            }
                        }
                    }
                    no++;
                } else {
                    no = data_022A4890[o->top + i];
                }
                func_ov07_022A40F0(no, 0xc, i * 2 + 1, i * 10 + 0x91, o->win5e);
            }
        }
        func_ov07_0229F5C8(o);
        break;
    case 11:
        sub_020677e0();
        func_ov07_022A10C4(o);
        func_ov07_022A1170(o);
        func_ov07_022A166C(o);
        func_ov07_022A198C(o);
        func_ov07_022A1B9C(o);
        sub_0207c034(0xa, 0, 1);
        sub_0207c21c(0xb, 0x10);
        o->state++;
        break;
    case 12:
        o->state = 0x14;
        break;
    case 20:
        func_ov07_022A3A70();
        func_ov07_022A4018(0, &data_022A4886, 0x120, 8);
        func_ov07_022A4018(1, &data_022A4888, -0x120, -8);
        func_ov07_022A4018(2, &data_022A4880, -0xd0, -6);
        func_ov07_022A0D98(o);
        func_ov07_022A0E84(o);
        func_ov07_022A32E8();
        s1.id = o->win5f;
        s1.b1 = 2;
        sub_02067fa8(&s1);
        o->state++;
        break;
    case 21:
        b = func_ov07_022A4048(2);
        a = func_ov07_022A0C60(o);
        c = sub_02068024(o->win5f);
        if (b != 0 && c != 0 && a != 0) {
            func_ov07_022A0BEC(o);
            func_ov07_022A0D24(o);
            func_ov07_022A1598(o);
            func_ov07_022A36E8();
            o->state++;
        }
        break;
    case 22:
        d = func_ov07_022A4048(0);
        b = func_ov07_022A4048(1);
        a = func_ov07_022A0E34(o);
        c = func_ov07_022A0EFC(o);
        if (d != 0 && b != 0 && a != 0 && c != 0) {
            func_ov07_022A0F4C(o);
            o->state++;
        }
        break;
    case 23:
        func_ov07_0229FFD8();
        o->state++;
        break;
    case 24:
        a = func_ov07_022A0FC4(o);
        c = func_ov07_022A3EE4();
        if (a != 0 && c != 0) {
            o->state++;
        }
        break;
    case 25:
        o->state = 0x1e;
        break;
    case 30:
        func_ov07_022A2068(o);
        func_ov07_022A237C(o);
        func_ov07_022A29A0(o);
        func_ov07_022A3114(o);
        func_ov07_022A2F40(o);
        func_ov07_022A3300(o);
        sub_02067588(&o->state, 0x406, 2, 0, 0);
        o->state++;
        break;
    case 31:
        break;
    case 0x406:
        sub_0204bfa4(3);
        func_ov07_022A3D78();
        func_ov07_022A30C4();
        func_ov07_022A3298();
        func_ov07_022A349C();
        func_ov07_022A32F4();
        func_ov07_022A2118(o);
        func_ov07_022A24AC(o);
        func_ov07_022A2A04(o);
        func_ov07_0229FFF4();
        func_ov07_022A3B10();
        func_ov07_022A0AF8();
        s2.id = o->win60;
        s2.b1 = 6;
        sub_02067fa8(&s2);
        s2.id = o->win62;
        s2.b1 = 6;
        sub_02067fa8(&s2);
        o->state++;
        break;
    case 0x407:
        a = sub_02068024(o->win60);
        sub_02068024(o->win62);
        if (a != 0) {
            func_ov07_022A0E10(o);
            o->win60 = 0xff;
            o->win62 = 0xff;
            reg_G2S_DB_BLDCNT = 0;
            o->state++;
        }
        break;
    case 0x408:
        func_ov07_022A4018(0, &data_022A4886, 0, -8);
        func_ov07_022A4018(1, &data_022A4888, 0, 8);
        o->state++;
        break;
    case 0x409:
        a = func_ov07_022A4048(0);
        b = func_ov07_022A4048(1);
        if (a != 0 && b != 0) {
            o->state++;
        }
        break;
    case 0x40a:
        o->state = 0;
        break;
    case 0x7ee:
        if (o->pageTouch != -1) {
            sub_0202b404(o->pageTouch);
            o->pageTouch = -1;
        }
        if (o->stepTouch != -1) {
            sub_0202b404(o->stepTouch);
            o->stepTouch = -1;
        }
        if (o->rowTouch != -1) {
            sub_0202b404(o->rowTouch);
            o->rowTouch = -1;
        }
        if (o->menuTouch != -1) {
            sub_0202b404(o->menuTouch);
            o->menuTouch = -1;
        }
        if (o->arrowTouch != -1) {
            sub_0202b404(o->arrowTouch);
            o->arrowTouch = -1;
        }
        if (o->modelTouch != -1) {
            sub_0202b404(o->modelTouch);
            o->modelTouch = -1;
        }
        if (o->data->wait++ < 0x10) {
            break;
        }
        sub_020677e0();
        func_ov07_0229E688(o);
        o->state++;
        return;
    case 0x7ef:
        func_ov07_0229AE90(data_022A4890[o->top + o->row]);
        o->state++;
        return;
    case 0x7f0:
        if (func_ov07_0229B0A8() == 0) {
            return;
        }
        func_ov07_0229E3C8();
        sub_02049cf0(0x1f);
        sub_02049d40(0x1f);
        return;
    case 0x7f1:
        func_ov07_022A0D98(o);
        q = sub_0204fbdc(o->win61);
        sub_0204fbf8(o->win61, q->x, 0x21);
        func_ov07_022A0E84(o);
        q = sub_0204fbdc(o->win62);
        sub_0204fbf8(o->win62, q->x, 3);
        o->state++;
        break;
    case 0x7f2:
        func_ov07_022A0F4C(o);
        q = sub_0204fbdc(o->win60);
        sub_0204fbf8(o->win60, 1, q->y);
        sub_02002860(REG_DB_BLDCNT_ADDR, 2, 0x3d, 0xa, 6);
        func_ov07_022A32E8();
        o->state++;
        break;
    case 0x7f3:
        func_ov07_022A2F40(o);
        func_ov07_022A3114(o);
        func_ov07_022A3300(o);
        o->state++;
        break;
    case 0x7f4:
        func_ov07_022A2068(o);
        func_ov07_022A237C(o);
        func_ov07_022A29A0(o);
        o->state++;
        break;
    case 0x7f5:
        sub_02049c54(0x1f);
        sub_02049ca0(0x1f);
        sub_0202e000(0, 0, 2);
        sub_0202e088(0, 0, 2);
        o->state++;
        break;
    case 0x7f6:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        if (sub_0204cf8c(-1) == 1) {
            break;
        }
        func_ov07_0229FD44();
        o->state++;
        break;
    case 0x7f7:
        sub_02067588(&o->state, 0x406, 2, 0, 0);
        o->state = 0x1f;
        break;
    case 0x384:
        o->state++;
        break;
    case 0x385:
        func_ov07_0229DC48(o);
        o->state++;
        return;
    case 0x386:
        func_ov07_022A076C();
        sub_020823d8(data_022A4894);
        data_022A4894 = 0;
        return;
    }
    sub_0205b154(data_022A4880, data_022A4884);
    sub_0205b1a4(100, 100);
    sub_0205b1ec(o->angle);
    func_ov07_0229FD60(o);
    func_ov07_0229FEAC();
    func_ov07_022A0210(o);
    func_ov07_022A0014(o);
    func_ov07_0229F820(o);
}

void func_ov07_0229F5C8(Guide *o)
{
    s32 i;
    s32 no;
    s32 v;

    v = sub_0207ea2c(o->dial);
    if (v == o->tab) {
        return;
    }
    o->tab = v;
    switch (o->tab) {
    case 0:
        data_022A4890 = o->data->lists[0];
        sub_02060004(o->list, data_022A4890);
        func_ov07_0229FD44();
        break;
    case 3:
        data_022A4890 = o->data->lists[1];
        sub_02060004(o->list, data_022A4890);
        func_ov07_0229FD44();
        break;
    case 2:
        data_022A4890 = o->data->lists[2];
        sub_02060004(o->list, data_022A4890);
        func_ov07_0229FD44();
        break;
    case 1:
        data_022A4890 = o->data->lists[3];
        sub_02060004(o->list, data_022A4890);
        func_ov07_0229FD44();
        break;
    case -1:
        data_022A4890 = o->data->lists[4];
        sub_02060004(o->list, data_022A4890);
        func_ov07_0229FD44();
        break;
    }
    for (i = 0; i < 8; i++) {
        if (data_022A4890[o->top + i] == 0xfffe || data_022A4890[o->top + i] == 0xffff || sub_020330f0(data_022A4890[o->top + i]) == 0) {
            sub_0207c21c(data_022A4960[i], 0x10);
        } else {
            sub_0207c284(data_022A4960[i], 0x10);
        }
        if (data_022A4890[o->top + i] != 0xfffe && data_022A4890[o->top + i] != 0xffff) {
            if (o->tab == 0) {
                no = o->top + i;
            } else if (o->tab == 1 || o->tab == 2 || o->tab == 3) {
                for (no = 0; no < 501; no++) {
                    if (o->data->lists[0][no] == data_022A4890[o->top + i]) {
                        break;
                    }
                }
            }
            no++;
        } else {
            no = data_022A4890[o->top + i];
        }
        func_ov07_022A40F0(no, 0xc, i * 2 + 1, i * 10 + 0x91, o->win5e);
    }
    if (o->tab == -1) {
        return;
    }
    sub_0204bfa4(0xe);
}

/* Four sprites in a ring around the turning picture; the same code as ov11 0x022A67C4. */
void func_ov07_0229F820(Guide *o)
{
    s16 a;
    s16 c;
    s16 x;
    s16 y;
    Fx32 sx1;
    Fx32 sy1;
    Fx32 sy4;
    Fx32 sy3;
    Fx32 sy2;
    Fx32 sx4;
    Fx32 sx3;
    Fx32 sx2;

    sub_0207d260(o->ring[0], 1);
    a = 0xe0 - o->angle;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += data_022A4880 + 100;
    y += data_022A4884 + 100;
    sub_0207c37c(o->ring[0], x, y);
    c = 0x100 - o->angle;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx1.v = sy1.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx1.v = sy1.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx1.v = sy1.v = 0x8000;
    }
    sub_0207c414(o->ring[0], sx1, sy1);

    sub_0207d260(o->ring[1], 1);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += data_022A4880 + 100;
    y += data_022A4884 + 100;
    sub_0207c37c(o->ring[1], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx2.v = sy2.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx2.v = sy2.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx2.v = sy2.v = 0x8000;
    }
    sub_0207c414(o->ring[1], sx2, sy2);

    sub_0207d260(o->ring[2], 1);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += data_022A4880 + 100;
    y += data_022A4884 + 100;
    sub_0207c37c(o->ring[2], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx3.v = sy3.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx3.v = sy3.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx3.v = sy3.v = 0x8000;
    }
    sub_0207c414(o->ring[2], sx3, sy3);

    sub_0207d260(o->ring[3], 1);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += data_022A4880 + 100;
    y += data_022A4884 + 100;
    sub_0207c37c(o->ring[3], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx4.v = sy4.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx4.v = sy4.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx4.v = sy4.v = 0x8000;
    }
    sub_0207c414(o->ring[3], sx4, sy4);
}

void func_ov07_0229FD44(void)
{
    Guide *o = data_022A4894;
    if (o != 0) {
        o->redraw = 1;
    }
}

void func_ov07_0229FD60(Guide *o)
{
    u16 v;
    s32 id;
    Offset *a;
    Sprite *b;

    if (o->redraw == 0) return;
    o->redraw = 0;
    v = data_022A4890[o->top + o->row];
    if ((u16)(v + 2) <= 1) {
        sub_021fd258(0, 0x40);
        return;
    }
    id = sub_020306dc(v);
    a = sub_0208020c(id);
    b = sub_0207c338(1);
    func_021FCD24(id, b->x + a->x, b->y + a->y, 0, 0, 0, 0, 0, 4, o->h18, 1, 0x40);
    b = sub_0207c2f4(5);
    func_021FCD24(id, b->x + a->x, b->y + a->y, 0, 0, 0, 0, 0, 8, o->h18, 0, 0);
}

void func_ov07_0229FEAC(void)
{
    Sprite *c;
    Sprite *d;
    Sprite *a;
    Sprite *b;
    Offset *p;

    a = func_021FD930(0, 0x40);
    b = func_021FD930(0, 0);
    c = sub_0207c338(1);
    d = sub_0207c2f4(5);
    if (c != 0) {
        c->x = data_022A4882 + 0x48;
        c->y = data_022A4886 + 0x90;
    }
    if (a != 0) {
        p = sub_0208020c(a->id);
        a->x = c->x + p->x;
        a->y = c->y - 0x60 + p->y;
    }
    if (d != 0) {
        d->x = data_022A4882 + 0x48;
        d->y = data_022A4886 - 0x90;
    }
    if (b != 0) {
        p = sub_0208020c(b->id);
        b->x = d->x + p->x;
        b->y = d->y - 0x60 + p->y;
    }
    sub_0207d298(1, 3);
    sub_0207d260(5, 3);
    sub_021fec18(0, 3, 0x40);
    sub_021fec18(0, 3, 0);
}

void func_ov07_0229FFD8(void)
{
    Guide *o = data_022A4894;
    if (o != 0) {
        o->visitor = 1;
    }
}

void func_ov07_0229FFF4(void)
{
    Guide *o = data_022A4894;
    if (o != 0) {
        o->visitor = 0x3e9;
    }
}

/* the small figure that walks in on the lower screen */
void func_ov07_022A0014(Guide *o)
{
    void *s;

    switch (o->visitor) {
    case 0:
        break;
    case 1:
        if ((u16)(data_022A4890[o->top + o->row] + 2) <= 1) {
            o->visitor = 0;
            return;
        }
        o->visitor = o->visitor + 1;
        sub_0206143c(sub_02030698(data_022A4890[o->top + o->row]), -0x20, 0x38, 0x10, 0);
        sub_02066e84(0, 0);
        sub_0206486c(0, 0, 0xe0, 0x38, 2);
        break;
    case 2:
        if (sub_02062370(0) == 0) {
            o->visitor = 0;
            return;
        }
        if (sub_02065048(0) == 0) {
            return;
        }
        o->visitor = o->visitor + 1;
        break;
    case 3:
        s = sub_02062370(0);
        if (s == 0) {
            o->visitor = 0;
            return;
        }
        sub_02066c44(0);
        sub_02062b9c(s, 0x11);
        o->visitor = 0;
        break;
    case 0x3e9:
        sub_020650a4(0);
        sub_02066c24(0);
        sub_0206486c(0, 0, -0x20, 0x38, 3);
        o->visitor = o->visitor + 1;
        break;
    case 0x3ea:
        if (sub_02062370(0) == 0) {
            o->visitor = 0;
            return;
        }
        if (sub_02065048(0) == 0) {
            return;
        }
        o->visitor = o->visitor + 1;
        break;
    case 0x3eb:
        sub_02061d5c(0);
        o->visitor = 0;
        break;
    }
}

void func_ov07_022A0210(Guide *o)
{
    Sprite *a = sub_0207c338(0);
    Sprite *b = sub_0207c2f4(0);
    s32 i;
    Panel *pos;
    s32 k;

    if (a != 0 && b != 0) {
        a->x = data_022A488A;
        a->y = data_022A4888 + 0x120;
        b->x = data_022A488A;
        b->y = data_022A4888;
    }
    pos = sub_0204fbdc(o->win5e);
    if (pos == 0) {
        return;
    }
    i = 0;
    k = 1;
    for (; i < 8; i++) {
        Sprite *s = sub_0207c2f4(data_022A4960[i]);
        s->x = pos->x * 8 + 8;
        s->y = (pos->y + k) * 8;
        k += 2;
    }
}

void func_ov07_022A02C0(void)
{
    char *const *q;

    func_ov07_022A0B1C();
    q = sub_0205adf0(0x59);
    data_022A48F0.paletteFile = sub_02081f10(&data_022A48F0.palette, q[0]);
    data_022A48F0.charFile = sub_02081e68(&data_022A48F0.chars, q[1]);
    data_022A48F0.screenFile = sub_02081fb8(&data_022A48F0.screen, q[2]);
    q = sub_0205adf0(0x60);
    data_022A4908.paletteFile = sub_02081f10(&data_022A4908.palette, q[0]);
    data_022A4908.charFile = sub_02081e68(&data_022A4908.chars, q[1]);
    data_022A4908.screenFile = sub_02081fb8(&data_022A4908.screen, q[2]);
}

#define FREE_FILE(f) do { \
    void *h = (f); \
    if (h != 0) { \
        if (h != 0) sub_020807cc(); \
        sub_020c6d28(g_0218EA0C, h); \
        (f) = 0; \
    } \
} while (0)

void func_ov07_022A0378(void)
{
    FREE_FILE(data_022A48F0.paletteFile);
    FREE_FILE(data_022A48F0.charFile);
    FREE_FILE(data_022A48F0.screenFile);
    FREE_FILE(data_022A4908.paletteFile);
    FREE_FILE(data_022A4908.charFile);
    FREE_FILE(data_022A4908.screenFile);
}

void func_ov07_022A04C0(void)
{
    VramCopy d = {0};
    ScreenCopy x = {0};
    Chars *chars;
    Palette *pal;
    Screen *scr;
    u32 palSize;

    chars = data_022A48F0.chars;
    d.src = chars->data;
    d.dest = sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = data_022A48F0.palette;
    palSize = sub_0207e2e4(data_022A48F0.paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    data_022A4898 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = data_022A48F0.screen;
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

    chars = data_022A4908.chars;
    d.src = chars->data;
    d.dest = (u8 *)sub_02002434() + 0x7000;
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = data_022A4908.palette;
    palSize = sub_0207e2e4(data_022A4908.paletteFile, pal) >> 1;
    sub_0204cba0(0xd0, (u16)palSize, pal->raw);
    scr = data_022A4908.screen;
    x.bg = 2;
    x.unk2 = 0x380;
    x.unk4 = 0xd;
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

    chars = data_022A48F0.chars;
    d.src = chars->data;
    d.dest = sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = data_022A48F0.palette;
    palSize = sub_0207e2e4(data_022A48F0.paletteFile, pal) >> 1;
    sub_0204cbb4(0, (u16)palSize, pal->raw);
    data_022A489C = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = data_022A48F0.screen;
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
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
}

void func_ov07_022A076C(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    *(u16 *)REG_BLDCNT_ADDR = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    *(u16 *)REG_DB_BLDCNT_ADDR = 0;
}

void func_ov07_022A0814(void)
{
    char *const *q = sub_0205adf0(0x7d);
    data_022A48D8.paletteFile = sub_02081f10(&data_022A48D8.palette, q[0]);
    data_022A48D8.charFile = sub_02081e68(&data_022A48D8.chars, q[1]);
    data_022A48D8.screenFile = sub_02081fb8(&data_022A48D8.screen, q[2]);
}

void func_ov07_022A0874(void)
{
    void *v;

    v = data_022A48D8.paletteFile;
    if (v != 0) {
        HeapFree(v);
        data_022A48D8.paletteFile = 0;
    }
    v = data_022A48D8.charFile;
    if (v != 0) {
        HeapFree(v);
        data_022A48D8.charFile = 0;
    }
    v = data_022A48D8.screenFile;
    if (v != 0) {
        HeapFree(v);
        data_022A48D8.screenFile = 0;
    }
}

void func_ov07_022A0920(void)
{
    Chars *chars;
    Palette *pal;
    VramCopy d = {0};
    ScreenCopy e = {0};

    chars = data_022A48D8.chars;
    d.src = chars->data;
    d.dest = sub_0200238c();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = data_022A48D8.palette;
    sub_0204cba0(0x100, (u16)(sub_0207e2e4(data_022A48D8.paletteFile, pal) >> 1), pal->raw);
    e.bg = 3;
    e.unk2 = 0;
    e.unk4 = 0;
    e.x = 0;
    e.y = 0;
    e.srcX = 0;
    e.srcY = 0;
    e.width = 0x20;
    e.height = 0x20;
    e.src = data_022A48D8.screen->data;
    e.srcWidth = 0x20;
    e.srcHeight = 0x20;
    sub_0204a3a4(&e);
    data_022A4880 = -0x60;
    data_022A4884 = 0x2e;
    sub_0205b154(-0x60, 0x2e);
    sub_0205b1a4(100, 100);
    sub_0205b1ec(0);
}

void func_ov07_022A0A40(Guide *o)
{
    u32 v;
    u8 b;

    func_ov07_022A0AD0();
    sub_0207ad14(data_022A488C);
    data_022A488C = -1;
    b = func_ov07_022A2E4C(data_022A4890[o->top + o->row])->b39;
    if (b > 0x14) {
        v = 0x191;
    } else {
        v = sub_020cb73c(b);
    }
    data_022A488C = sub_0207aaa8(v, 0x18, 0x38, 7, 0);
}

void func_ov07_022A0AD0(void)
{
    sub_0207ad14(data_022A488C);
    data_022A488C = -1;
}

void func_ov07_022A0AF4(void)
{
}

void func_ov07_022A0AF8(void)
{
    sub_0207ad14(data_022A488C);
    data_022A488C = -1;
}

void func_ov07_022A0B1C(void)
{
    char *const *h = sub_0205adf0(0x7b);
    sub_0204e82c(2, 1);
    sub_0204f4a4(0);
    sub_0204e89c(h, 0, -1, 2);
    sub_0204e848(2, 1);
    sub_0204f4a4(1);
    sub_0204e8b8(h, 1, -1, 2);
}

void func_ov07_022A0B80(Guide *o)
{
    PanelSetup d;

    d.f00 = 0;
    d.f04 = 0x20;
    d.f08 = 1;
    d.f0c = 0;
    d.f10 = 0;
    d.f14 = 0;
    d.f18 = 0x12;
    d.f1c = 0x12;
    d.f20 = 0;
    d.f22 = 0;
    d.f24 = 0xffff;
    d.f26 = 0xffff;
    d.f28 = 0xffff;
    d.f2c = 0;
    o->win5e = sub_0204f510(&d);
}

void func_ov07_022A0BEC(Guide *o)
{
    if (o->win5e == 0xff) {
        return;
    }
    sub_0204f99c(o->win5e);
    o->win5e = 0xff;
}

BOOL func_ov07_022A0C10(Guide *o)
{
    BOOL r = 0;
    Panel *e = sub_0204fbdc(o->win5e);
    s32 v;
    s32 a, b;
    if (e == 0) {
        return 1;
    }
    a = e->x;
    b = e->y;
    v = (s16)(a - 1);
    if (v <= 14) {
        v = 14;
        r = 1;
    }
    sub_0204fbf8(o->win5e, v, b);
    return r;
}

BOOL func_ov07_022A0C60(Guide *o)
{
    BOOL r = 0;
    Panel *e = sub_0204fbdc(o->win5e);
    s32 v;
    s32 a, b;
    if (e == 0) {
        return 1;
    }
    a = e->x;
    b = e->y;
    v = (s16)(a + 1);
    if (v >= 32) {
        v = 32;
        r = 1;
    }
    sub_0204fbf8(o->win5e, v, b);
    return r;
}

void func_ov07_022A0CB0(Guide *o)
{
    PanelSetup d;

    d.f00 = 1;
    d.f04 = 0x20;
    d.f08 = 4;
    d.f0c = 1;
    d.f10 = 0x12;
    d.f14 = 0;
    d.f18 = 0xf;
    d.f1c = 0x12;
    d.f20 = 0;
    d.f22 = 0;
    d.f24 = 0xffff;
    d.f26 = 0xffff;
    d.f28 = 0xffff;
    d.f2c = 0;
    o->win5f = sub_0204f510(&d);
}

void func_ov07_022A0D24(Guide *o)
{
    if (o->win5f == 0xff) {
        return;
    }
    sub_0204f99c(o->win5f);
    o->win5f = 0xff;
}

BOOL func_ov07_022A0D48(Guide *o)
{
    BOOL r = 0;
    Panel *e = sub_0204fbdc(o->win5f);
    s32 v;
    s32 a, b;
    if (e == 0) {
        return 1;
    }
    a = e->x;
    b = e->y;
    v = (s16)(a - 1);
    if (v <= 17) {
        v = 17;
        r = 1;
    }
    sub_0204fbf8(o->win5f, v, b);
    return r;
}

void func_ov07_022A0D98(Guide *o)
{
    PanelSetup d;

    d.f00 = 1;
    d.f04 = 0x10;
    d.f08 = -0xe;
    d.f0c = 1;
    d.f10 = 0;
    d.f14 = 0x12;
    d.f18 = 0x11;
    d.f1c = 0xe;
    d.f20 = 0;
    d.f22 = 0;
    d.f24 = 0xffff;
    d.f26 = 0xffff;
    d.f28 = 0xffff;
    d.f2c = 0;
    o->win61 = sub_0204f510(&d);
}

void func_ov07_022A0E10(Guide *o)
{
    if (o->win61 == 0xff) {
        return;
    }
    sub_0204f99c(o->win61);
    o->win61 = 0xff;
}

BOOL func_ov07_022A0E34(Guide *o)
{
    BOOL r = 0;
    Panel *e = sub_0204fbdc(o->win61);
    s32 v;
    s32 a, b;
    if (e == 0) {
        return 1;
    }
    b = e->y;
    a = e->x;
    v = (s16)(b + 1);
    if (v >= 33) {
        v = 33;
        r = 1;
    }
    sub_0204fbf8(o->win61, a, v);
    return r;
}

void func_ov07_022A0E84(Guide *o)
{
    PanelSetup d;

    d.f00 = 0;
    d.f04 = 0x10;
    d.f08 = -0x2c;
    d.f0c = 1;
    d.f10 = 0;
    d.f14 = 0x12;
    d.f18 = 0x11;
    d.f1c = 0xe;
    d.f20 = 0;
    d.f22 = 0;
    d.f24 = 0xffff;
    d.f26 = 0xffff;
    d.f28 = 0xffff;
    d.f2c = 0;
    o->win62 = sub_0204f510(&d);
}

BOOL func_ov07_022A0EFC(Guide *o)
{
    BOOL r = 0;
    Panel *e = sub_0204fbdc(o->win62);
    s32 v;
    s32 a, b;
    if (e == 0) {
        return 1;
    }
    b = e->y;
    a = e->x;
    v = (s16)(b + 1);
    if (v >= 3) {
        v = 3;
        r = 1;
    }
    sub_0204fbf8(o->win62, a, v);
    return r;
}

void func_ov07_022A0F4C(Guide *o)
{
    PanelSetup d;

    d.f00 = 1;
    d.f04 = -0x20;
    d.f08 = 4;
    d.f0c = 1;
    d.f10 = 0x21;
    d.f14 = 0;
    d.f18 = 0x1f;
    d.f1c = 0x13;
    d.f20 = 0;
    d.f22 = 0;
    d.f24 = 0xffff;
    d.f26 = 0xffff;
    d.f28 = 0xffff;
    d.f2c = 0;
    o->win60 = sub_0204f510(&d);
}

s32 func_ov07_022A0FC4(Guide *o)
{
    Panel *pos;
    s32 r;
    s16 v;
    s32 b;

    r = 0;
    pos = sub_0204fbdc(o->win60);
    if (pos == 0) {
        return 1;
    }
    b = pos->y;
    v = pos->x + 2;
    if (v >= 1) {
        v = 1;
        r = v;
    }
    sub_0204fbf8(o->win60, v, b);
    sub_02002860(REG_DB_BLDCNT_ADDR, 2, 0x3d, 10, 6);
    return r;
}

void func_ov07_022A1034(Guide *o)
{
    sub_0204fe74(o->win60, 0, 3, 0x20, 0x14, 0);
    sub_0204ff40(o->win60);
}

void func_ov07_022A1070(Guide *o)
{
    DialSetup a;
    a.a = 4;
    a.b = 0x92;
    a.c = 0x64;
    a.d = 0x20;
    a.f = 4;
    a.e = 0x30;
    a.g = o->tab;
    o->dial = sub_0207e360(&a);
}

void func_ov07_022A10C4(Guide *o)
{
    sub_0207e450(o->dial);
    o->dial = -1;
}

void func_ov07_022A10E0(Guide *o)
{
    ScrollSetup d;

    o->knob = sub_0207a944(0x15c, 0, 0, 1, 0);
    d.f00 = o->top;
    d.f02 = o->rows;
    d.f04 = o->topMax + o->rows;
    d.f06 = 0xe8;
    d.f08 = 0x10;
    d.f0a = 0x10;
    d.f0c = 0x80;
    d.f10 = o->knob;
    d.f14 = 0;
    d.f16 = -8;
    o->scrollBar = sub_020774a4(0, &d);
}

void func_ov07_022A1170(Guide *o)
{
    sub_0207ac54(o->knob);
    sub_0207765c(o->scrollBar);
    o->scrollBar = -1;
}

/* Opens the list of 8 rows: selects the list of the current tab, allocates one text window per row, places the icons and
   writes the row numbers. */
void func_ov07_022A1194(Guide *o)
{
    ListSetup list;
    Panel *win;
    s32 i;
    s32 no;

    sub_0204f4a4(2);
    sub_0204edbc(1, 2, 0xe);
    if (o->names == 0) {
        o->names = sub_0206006c();
        o->numbers = sub_020600f4(o->names);
    }
    switch (o->tab) {
    case 0:
        data_022A4890 = o->data->lists[0];
        break;
    case 3:
        data_022A4890 = o->data->lists[1];
        break;
    case 2:
        data_022A4890 = o->data->lists[2];
        break;
    case 1:
        data_022A4890 = o->data->lists[3];
        break;
    case -1:
        data_022A4890 = o->data->lists[4];
        break;
    }
    list.unk8 = 2;
    o->rows = 8;
    o->topMax = func_ov07_022A2B54() - o->rows;
    list.unk9 = 9;
    list.unkA = 1;
    list.unkC = 1;
    list.names = o->names;
    list.ids = data_022A4890;
    list.unkE = -1;
    list.visible = o->rows;
    list.count = o->topMax + o->rows;
    list.places = data_022A46CC;
    list.top = o->top;
    list.win = o->win5e;
    list.unk18 = 0;
    list.unk1A = 0;
    win = sub_0204fbdc(o->win5e);
    for (i = 0; i < list.visible; i++) {
        data_022A4B60[i].h4 = list.unk8;
        data_022A4B60[i].firstTile = list.unkA;
        data_022A4B60[i].color = 1;
        data_022A4B60[i].width = list.unk9;
        data_022A4B60[i].height = 2;
        data_022A4B60[i].tiles = Alloc(list.unk9 * 0x40, -8);
        data_022A4B60[i].map = Alloc(list.unk9 * 4, -8);
        sub_0207ee30(data_022A4B60[i].tiles);
        sub_0207ee30(data_022A4B60[i].map);
        data_022A4B60[i].id = 0;
        data_022A4960[i] = sub_0207a944(0x240, win->x * 8 + 8, (win->y + (i * 2 + 1)) * 8, 4, 0);
        if (data_022A4890[o->top + i] == 0xfffe || data_022A4890[o->top + i] == 0xffff || !sub_020330f0(data_022A4890[o->top + i])) {
            sub_0207c21c(data_022A4960[i], 0x10);
        }
        if (data_022A4890[o->top + i] != 0xfffe && data_022A4890[o->top + i] != 0xffff) {
            if (o->tab == 0) {
                no = o->top + i;
            } else if (o->tab == 1 || o->tab == 2 || o->tab == 3) {
                for (no = 0; no < 501; no++) {
                    if (o->data->lists[0][no] == data_022A4890[o->top + i]) {
                        break;
                    }
                }
            }
            no++;
        } else {
            no = data_022A4890[o->top + i];
        }
        func_ov07_022A40F0(no, 0xc, i * 2 + 1, i * 10 + 0x91, o->win5e);
    }
    list.text = data_022A4B60;
    for (i = 0; i < 8; i++) {
        list.grey[i] = 0;
    }
    o->list = sub_0205fb14(&list);
}

void func_ov07_022A1598(Guide *o)
{
    s32 i;
    sub_0204f4a4(2);
    sub_0205fc44(o->list);
    for (i = 0; i < 8; i++) {
        sub_0207ac54(data_022A4960[i]);
        data_022A4960[i] = -1;
    }
    o->list = -1;
}

/* ---- touch areas and keys ---- */

/* one page up or down */
void func_ov07_022A15E0(Guide *o)
{
    s32 i;
    s32 k;
    Menu *menu;

    o->pageTouch = sub_0202a7c4(0x32, 0, func_ov07_022A1694);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A46BC[k], data_022A46BC[k + 1], data_022A46BC[k + 2], data_022A46BC[k + 3], 0, o->pageTouch);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    menu = sub_02082478(o->pageTouch);
    menu->count = 0x20;
    menu->delay = 0x20;
}

void func_ov07_022A166C(Guide *o)
{
    if (o->pageTouch == -1) {
        return;
    }
    sub_0202b404(o->pageTouch);
    o->pageTouch = -1;
}

void func_ov07_022A1694(s32 hit, s32 b, Menu *menu)
{
    Guide *o = data_022A4894;

    if (func_ov07_022A2AA4(data_022A46BC, 2) == 0) {
        if (sub_0208113c() != 0) {
            return;
        }
        if ((sub_02080aec() & 0x20) != 0 || (sub_02080aec() & 0x10) != 0) {
            if ((sub_02080aec() & 0x20) != 0) {
                if (o->top <= 0) {
                    return;
                }
                o->top = o->top - 7;
                if (o->top < 0) {
                    o->top = 0;
                }
                sub_020778c4(o->scrollBar, o->top);
                func_ov07_0229FD44();
                sub_0204bfa4(0);
                return;
            }
            if ((sub_02080aec() & 0x10) != 0) {
                if (o->top >= o->topMax) {
                    return;
                }
                o->top = o->top + 7;
                if (o->top > o->topMax) {
                    o->top = o->topMax;
                }
                sub_020778c4(o->scrollBar, o->top);
                func_ov07_0229FD44();
                sub_0204bfa4(0);
                return;
            }
        }
        return;
    }
    if (hit == -1) {
        menu->count = 0x20;
        menu->delay = 0x20;
    }
    switch (hit) {
    case 0:
        if (o->top <= 0) {
            return;
        }
        menu->count = menu->count + 1;
        if (menu->count < menu->delay) {
            return;
        }
        o->top = o->top - 7;
        if (o->top < 0) {
            o->top = 0;
        }
        sub_020778c4(o->scrollBar, o->top);
        func_ov07_0229FD44();
        menu->count = 0;
        menu->delay = menu->delay - 8;
        if (menu->delay < 4) {
            menu->delay = 4;
        }
        return;
    case 1:
        if (o->top >= o->topMax) {
            return;
        }
        menu->count = menu->count + 1;
        if (menu->count < menu->delay) {
            return;
        }
        o->top = o->top + 7;
        if (o->top > o->topMax) {
            o->top = o->topMax;
        }
        sub_020778c4(o->scrollBar, o->top);
        func_ov07_0229FD44();
        menu->count = 0;
        menu->delay = menu->delay - 8;
        if (menu->delay < 4) {
            menu->delay = 4;
        }
        return;
    }
}

/* one row up or down */
void func_ov07_022A18A8(Guide *o)
{
    s32 i;
    s32 k;
    Menu *menu;

    o->stepTouch = sub_0202a7c4(0x32, 0, func_ov07_022A19C4);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A468A[k], data_022A468A[k + 1], data_022A468A[k + 2], data_022A468A[k + 3], 0, o->stepTouch);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    menu = sub_02082478(o->stepTouch);
    menu->count = 0x20;
    menu->delay = 0x20;
    sub_0207a6a4(0x161, 0xa8, 0, 4, 0, 3);
    sub_0207a6a4(0x162, 0xa8, 0x90, 4, 0, 4);
    sub_0207c21c(3, 0x10);
    sub_0207c21c(4, 0x10);
}

void func_ov07_022A198C(Guide *o)
{
    if (o->stepTouch != -1) {
        sub_0202b404(o->stepTouch);
        o->stepTouch = -1;
    }
    sub_0207ac54(3);
    sub_0207ac54(4);
}

void func_ov07_022A19C4(s32 hit, s32 b, Menu *menu)
{
    Guide *o = data_022A4894;

    if (func_ov07_022A2AA4(data_022A468A, 2) == 0) {
        return;
    }
    if (hit == -1) {
        menu->count = 0x20;
        menu->delay = 0x20;
    }
    switch (hit) {
    case 0:
        if (o->top <= 0) {
            return;
        }
        menu->count = menu->count + 1;
        if (menu->count < menu->delay) {
            return;
        }
        o->top = o->top - 1;
        sub_020778c4(o->scrollBar, o->top);
        func_ov07_0229FD44();
        menu->count = 0;
        menu->delay = menu->delay - 8;
        if (menu->delay < 4) {
            menu->delay = 4;
        }
        return;
    case 1:
        if (o->top >= o->topMax) {
            return;
        }
        menu->count = menu->count + 1;
        if (menu->count < menu->delay) {
            return;
        }
        o->top = o->top + 1;
        sub_020778c4(o->scrollBar, o->top);
        func_ov07_0229FD44();
        menu->count = 0;
        menu->delay = menu->delay - 8;
        if (menu->delay < 4) {
            menu->delay = 4;
        }
        return;
    }
}

/* the rows of the list */
void func_ov07_022A1AF8(Guide *o)
{
    s32 i;
    s32 k;
    Menu *menu;

    o->rowTouch = sub_0202a7c4(0x32, o->row, func_ov07_022A1BC4);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A470C[k], data_022A470C[k + 1], data_022A470C[k + 2], data_022A470C[k + 3], 0, o->rowTouch);
        i = i + 1;
        k = k + 4;
    } while (i < 8);
    menu = sub_02082478(o->rowTouch);
    menu->count = 0x20;
    menu->delay = 0x20;
    menu->glow = 0x40;
    menu->glowStep = -4;
    menu->locked = 0;
}

void func_ov07_022A1B9C(Guide *o)
{
    if (o->rowTouch == -1) {
        return;
    }
    sub_0202b404(o->rowTouch);
    o->rowTouch = -1;
}

void func_ov07_022A1BC4(s32 hit, s32 b, Menu *menu)
{
    s32 i;
    s32 moved;
    s32 chosen;
    Guide *o;
    s32 id;

    o = data_022A4894;
    id = sub_020824b8(menu);
    moved = 0;
    chosen = 0;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            menu->locked = 0;
        }
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
    }
    if (func_ov07_022A2AA4(data_022A470C, 8) == 0 && sub_0208114c() != 0) {
        menu->locked = 1;
    }
    if (menu->locked == 1) {
        return;
    }

    if ((sub_02080abc() & 1) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        if (data_022A4890[o->top + o->row] != 0xfffe && data_022A4890[o->top + o->row] != 0xffff) {
            chosen = 1;
            o->state++;
            sub_020677e0();
            func_ov07_022A1B9C(o);
        }
        func_ov07_0229FD44();
    } else if (sub_0202b868(id) != 0) {
        if (data_022A4890[o->top + o->row] != 0xfffe && data_022A4890[o->top + o->row] != 0xffff) {
            chosen = 1;
            o->state++;
            sub_020677e0();
            func_ov07_022A1B9C(o);
        }
    } else if ((sub_02080abc() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
        sub_0204bfa4(3);
        o->state = 900;
        func_ov07_022A1B9C(o);
    }

    if (hit == -1) {
        menu->count = 0x20;
        menu->delay = 0x20;
    }
    if (o->top <= 0) {
        sub_0207c21c(3, 0x10);
    } else {
        sub_0207c284(3, 0x10);
    }
    if (o->top >= o->topMax) {
        sub_0207c21c(4, 0x10);
    } else {
        sub_0207c284(4, 0x10);
    }

    switch (o->row) {
    case 0:
        if (o->top > 0 && (sub_02080aec() & 0x40) && func_ov07_022A2AA4(data_022A470C, 8) != 1) {
            o->top--;
            sub_020778c4(o->scrollBar, o->top);
            func_ov07_0229FD44();
            sub_0204bfa4(0);
            moved = 1;
        }
        break;
    case 7:
        if (o->top < o->topMax && (sub_02080aec() & 0x80) && func_ov07_022A2AA4(data_022A470C, 8) != 1) {
            o->top++;
            sub_020778c4(o->scrollBar, o->top);
            func_ov07_0229FD44();
            sub_0204bfa4(0);
            moved = 1;
        }
        break;
    }

    if (chosen != 1) {
        switch (hit) {
        case 0:
        case 7:
            if (o->row != hit) {
                o->row = hit;
                func_ov07_0229FD44();
                moved = 1;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            menu->count = 0x20;
            menu->delay = 0x20;
            if (o->row != hit) {
                o->row = hit;
                func_ov07_0229FD44();
                moved = 1;
            }
            break;
        }
    }

    if (chosen == 1) {
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
        sub_0204bfa4(1);
    } else if (moved == 1) {
        menu->glow = 0x40;
        menu->glowStep = -4;
        for (i = 0; i < 8; i++) {
            if (o->row == i) {
                sub_0204c8ac(i + 0x31, 1, 8);
            } else {
                sub_0204c8ac(i + 0x31, 1, 0);
            }
        }
        sub_0204c1fc();
    } else {
        menu->glow += menu->glowStep;
        if (menu->glow < 0) {
            menu->glow = 0;
            menu->glowStep *= -1;
        } else if (menu->glow > 0x40) {
            menu->glow = 0x40;
            menu->glowStep *= -1;
        }
        sub_0204c8ac(o->row + 0x31, 1, menu->glow / 8);
        sub_0204c1fc();
    }
}

/* the menu of the lower screen */
void func_ov07_022A2068(Guide *o)
{
    s32 i;
    s32 k;
    Menu *menu;

    o->menuTouch = sub_0202a7c4(0x32, 0, func_ov07_022A2140);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A46EC[k], data_022A46EC[k + 1], data_022A46EC[k + 2], data_022A46EC[k + 3], 0, o->menuTouch);
        i = i + 1;
        k = k + 4;
    } while (i < 4);
    o->choice = 0;
    o->page = 0;
    menu = sub_02082478(o->menuTouch);
    menu->locked = 0;
    sub_0207c034(data_022A469C[o->choice], 1, -1);
}

void func_ov07_022A2118(Guide *o)
{
    if (o->menuTouch == -1) {
        return;
    }
    sub_0202b404(o->menuTouch);
    o->menuTouch = -1;
}

void func_ov07_022A2140(s32 hit, s32 b, Menu *menu)
{
    s32 i;
    Guide *o;
    s32 id;
    s32 changed;

    o = data_022A4894;
    id = sub_020824b8(menu);
    changed = 0;
    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            menu->locked = 0;
        }
    }
    if (func_ov07_022A2AA4(data_022A46EC, 4) == 0) {
        if (sub_0208114c() != 0) {
            menu->locked = 1;
        }
    }
    if (menu->locked == 1) {
        return;
    }
    switch (hit) {
    case 0:
        if (o->choice != hit) {
            o->choice = hit;
            changed = 1;
        }
        break;
    case 1:
        if (o->choice != hit) {
            o->choice = hit;
            changed = 1;
        }
        break;
    case 2:
        if (o->choice != hit) {
            o->choice = hit;
            changed = 1;
        }
        break;
    case 3:
        if (o->choice != hit) {
            o->choice = hit;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        for (i = 0; i < 4; i++) {
            if (o->choice == i) {
                sub_0207c034(data_022A469C[o->choice], 1, -1);
            } else {
                sub_0207c034(data_022A469C[i], 0, -1);
            }
        }
    }
    if ((sub_02080abc() & 1) == 0 && sub_020801a8(0x38, 0xa8, 0x38, 0x10) == 0) {
        if (sub_0202b868(id) == 0) {
            return;
        }
    }
    func_ov07_022A3D78();
    sub_0204bfa4(1);
    switch (o->choice) {
    case 0:
        func_ov07_022A0AF8();
        func_ov07_022A1034(o);
        func_ov07_022A3300(o);
        break;
    case 1:
        func_ov07_022A1034(o);
        func_ov07_022A0A40(o);
        func_ov07_022A0AF4();
        func_ov07_022A3DEC(o);
        func_ov07_022A3D04();
        func_ov07_022A3744(o);
        break;
    case 2:
        o->state = 0x7ee;
        o->data->wait = 0;
        sub_020677e0();
        break;
    case 3:
        sub_020677e0();
        o->state = 0x406;
        break;
    }
    o->page = o->choice;
}

/* the previous or the next species while one is open */
void func_ov07_022A237C(Guide *o)
{
    s32 i;
    s32 k;
    Menu *menu;
    s32 id;

    o->arrowTouch = sub_0202a7c4(0x3c, 0, func_ov07_022A24E4);
    sub_0207a6a4(0x16b, 0, 0x4e, 9, 0, 0xc);
    sub_0207d260(0xc, 2);
    sub_0207a6a4(0x16a, 0x72, 0x5c, 9, 0, 0xd);
    sub_0207d260(0xc, 2);
    sub_0207c21c(0xc, 0x10);
    sub_0207c21c(0xd, 0x10);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(data_022A46AC[k], data_022A46AC[k + 1], data_022A46AC[k + 2], data_022A46AC[k + 3], 0, o->arrowTouch);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
    menu = sub_02082478(o->arrowTouch);
    menu->count = 0x20;
    menu->delay = 0x20;
    menu->locked = 0;
    id = sub_020824b8(menu);
    sub_0202bca4(0, id);
    sub_0202bca4(1, id);
}

void func_ov07_022A24AC(Guide *o)
{
    if (o->arrowTouch != -1) {
        sub_0202b404(o->arrowTouch);
        o->arrowTouch = -1;
    }
    sub_0207ac54(0xc);
    sub_0207ac54(0xd);
}

void func_ov07_022A24E4(s32 hit, s32 b, Menu *menu)
{
    s32 id;
    s32 changed;
    Guide *o;
    s8 oldRow;
    u16 oldTop;
    s32 moved;
    s32 at;
    s32 i;
    s32 found;

    o = data_022A4894;
    id = sub_020824b8(menu);
    changed = 0;
    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            menu->locked = 0;
        }
    }
    if (func_ov07_022A2AA4(data_022A46AC, 2) == 0) {
        if ((sub_02080aac() & 0x20) != 0) {
            hit = 0;
        } else if ((sub_02080aac() & 0x10) != 0) {
            hit = 1;
        } else if (sub_0208114c() != 0) {
            menu->locked = 1;
        }
    }
    if (menu->locked == 1) {
        return;
    }
    if (hit == -1) {
        menu->count = 0x20;
        menu->delay = 0x20;
    }
    switch (hit) {
    case 0:
        menu->count++;
        if (menu->count < menu->delay) {
            break;
        }
        oldRow = o->row;
        oldTop = o->top;
        moved = 1;
        while (1) {
            o->row--;
            if (o->row < 0) {
                o->row = 0;
                o->top--;
                if (o->top < 0) {
                    o->top = 0;
                    moved = 0;
                }
                if (o->top != o->lastTop) {
                    o->lastTop = o->top;
                }
            }
            at = o->top + o->row;
            if (data_022A4890[at] == 0xfffe || data_022A4890[at] == 0xffff) {
                if (at <= 0) {
                    sub_0207c21c(0xc, 0x10);
                    o->row = oldRow;
                    o->top = oldTop;
                    moved = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (moved != 0) {
            sub_0207c284(0xc, 0x10);
            func_ov07_0229FD44();
            func_ov07_0229FFD8();
        }
        menu->count = 0;
        menu->delay -= 8;
        if (menu->delay < 4) {
            menu->delay = 4;
        }
        if (moved != 0) {
            changed = 1;
        }
        break;
    case 1:
        menu->count++;
        if (menu->count < menu->delay) {
            break;
        }
        oldRow = o->row;
        oldTop = o->top;
        moved = 1;
        while (1) {
            o->row++;
            if (o->row > o->rows - 1) {
                o->row = o->rows - 1;
                o->top++;
                if (o->top > o->topMax) {
                    o->top = o->topMax;
                    moved = 0;
                }
                if (o->top != o->lastTop) {
                    o->lastTop = o->top;
                }
            }
            at = o->top + o->row;
            if (data_022A4890[at] == 0xfffe || data_022A4890[at] == 0xffff) {
                if (at >= o->topMax + o->rows - 1) {
                    sub_0207c21c(0xd, 0x10);
                    o->row = oldRow;
                    o->top = oldTop;
                    moved = 0;
                    break;
                }
            } else {
                break;
            }
        }
        if (moved != 0) {
            sub_0207c284(0xd, 0x10);
            func_ov07_0229FD44();
            func_ov07_0229FFD8();
        }
        menu->count = 0;
        menu->delay -= 8;
        if (menu->delay < 4) {
            menu->delay = 4;
        }
        if (moved != 0) {
            changed = 1;
        }
        break;
    }

    found = 0;
    for (i = 0; i < o->row + o->top; i++) {
        if (data_022A4890[i] != 0xfffe && data_022A4890[i] != 0xffff) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        sub_0207c21c(0xc, 0x10);
        sub_0202bca4(0, id);
    } else {
        sub_0207c284(0xc, 0x10);
        sub_0202bce8(0, id);
    }
    found = 0;
    for (i = o->row + o->top + 1; i < o->rows + o->topMax; i++) {
        if (data_022A4890[i] != 0xfffe && data_022A4890[i] != 0xffff) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        sub_0207c21c(0xd, 0x10);
        sub_0202bca4(1, id);
    } else {
        sub_0207c284(0xd, 0x10);
        sub_0202bce8(1, id);
    }
    if (changed != 1) {
        return;
    }
    sub_0204bfa4(0);
    func_ov07_022A2F40(o);
    func_ov07_022A3114(o);
    func_ov07_022A3D78();
    switch (o->page) {
    case 0:
        func_ov07_022A0AF8();
        func_ov07_022A1034(o);
        func_ov07_022A3300(o);
        return;
    case 1:
        func_ov07_022A1034(o);
        func_ov07_022A0A40(o);
        func_ov07_022A0AF4();
        func_ov07_022A3DEC(o);
        func_ov07_022A3D04();
        func_ov07_022A3744(o);
        return;
    case 2:
        func_ov07_022A0AF8();
        func_ov07_022A1034(o);
        return;
    }
}

/* a touch on the picture plays its animation */
void func_ov07_022A29A0(Guide *o)
{
    Menu *menu;

    o->modelTouch = sub_0202a7c4(0x34, 0, func_ov07_022A2A40);
    sub_0202b93c(0x20, 8, 0x52, 0x80, 0, o->modelTouch);
    menu = sub_02082478(o->modelTouch);
    menu->count = 0;
    menu->locked = 0;
}

void func_ov07_022A2A04(Guide *o)
{
    if (o->modelTouch != -1) {
        sub_0202b404(o->modelTouch);
        o->modelTouch = -1;
    }
    func_021FD994(0, 0, -1, 0);
}

void func_ov07_022A2A40(s32 hit, s32 b, Menu *menu)
{
    if (sub_0202b868(sub_020824b8(menu)) != 0 || (sub_02080abc() & 0x800) != 0) {
        func_021FD994(0, 1, 1, 0);
    }
    if (func_021FED14(0, 0) == 0) {
        return;
    }
    func_021FD994(0, 0, -1, 0);
}

/* 1 = the pen is in one of the areas */
s32 func_ov07_022A2AA4(const s16 *areas, s32 count)
{
    s32 x = -1;
    s32 y = -1;
    s32 i;
    s32 k;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    i = 0;
    if (0 < count) {
        k = 0;
        do {
            if (areas[k] <= x) {
                if (areas[k] + areas[k + 2] >= x) {
                    if (areas[k + 1] <= y) {
                        if (areas[k + 1] + areas[k + 3] >= y) {
                            return 1;
                        }
                    }
                }
            }
            i++;
            k += 4;
        } while (i < count);
    }
    return 0;
}

/* ---- the five lists of species ---- */

s16 func_ov07_022A2B54(void)
{
    s32 i;
    s32 count;

    count = 0;
    i = 0x41;
    do {
        if (func_ov07_022A2E4C(i)->b3b != 0) {
            count++;
        }
        i++;
    } while (i < 0x1F5);
    return count;
}

void func_ov07_022A2B94(u16 *out)
{
    s32 i;
    s32 n;
    s32 a;
    s32 b;

    sub_0201a154(out, -1, 0x3ea);
    n = 0;
    i = 0;
    do {
        if (func_ov07_022A2E4C(i)->b3b != 0) {
            a = sub_020330f0(i);
            b = sub_020331d4(i);
            if (a != 0 || b != 0) {
                out[n] = i;
            } else {
                out[n] = 0xfffe;
            }
            n++;
        }
        i++;
    } while (i < 0x1f5);
}

void func_ov07_022A2C18(u16 *out)
{
    s32 n;
    s32 *list;
    s32 cnt;
    s32 i;
    s32 a;
    s32 b;

    sub_0201a154(out, -1, 0x3ea);
    list = sub_02032e88();
    cnt = sub_0202a560();
    n = 0;
    i = 0;
    if (cnt > 0) {
        do {
            if (func_ov07_022A2E4C(list[i])->b3b != 0) {
                a = sub_020330f0(list[i]);
                b = sub_020331d4(list[i]);
                if (a != 0 || b != 0) {
                    out[n] = list[i];
                } else {
                    out[n] = 0xfffe;
                }
                n++;
            }
            i++;
        } while (i < cnt);
    }
}

void func_ov07_022A2CB4(u16 *out)
{
    s16 i;
    s16 j;

    func_ov07_022A2B94(out);
    i = 0;
    do {
        j = 500;
        if (i < 500) {
            do {
                u16 x = out[j];
                u16 y = out[j - 1];
                if ((s16)x >= 0) {
                    if ((s16)y < 0) {
                        out[j] = y;
                        out[j - 1] = x;
                    } else {
                        Entry *e = func_ov07_022A2E4C(x);
                        Entry *f = func_ov07_022A2E4C(y);
                        if (e->b3 < f->b3) {
                            u16 t = out[j];
                            out[j] = out[j - 1];
                            out[j - 1] = t;
                        }
                    }
                }
                j--;
            } while (i < j);
        }
        i = i + 1;
    } while (i < 0x1f5);
}

void func_ov07_022A2D70(u16 *out)
{
    s16 i;
    s16 j;

    func_ov07_022A2B94(out);
    i = 0;
    do {
        j = 500;
        if (i < 500) {
            do {
                u16 x = out[j];
                u16 y = out[j - 1];
                if ((s16)x >= 0) {
                    if ((s16)y < 0) {
                        out[j] = y;
                        out[j - 1] = x;
                    } else {
                        SpeciesCount *e = sub_02033c34(x);
                        SpeciesCount *f = sub_02033c34(y);
                        if (e->c > f->c) {
                            u16 t = out[j];
                            out[j] = out[j - 1];
                            out[j - 1] = t;
                        }
                    }
                }
                j--;
            } while (i < j);
        }
        i = i + 1;
    } while (i < 0x1f5);
}

void func_ov07_022A2E34(u16 *out)
{
    sub_0201a154(out, -1, 0x3ea);
}

Entry *func_ov07_022A2E4C(s32 i)
{
    return &data_022A4894->data->entries[i];
}

void func_ov07_022A2E70(Guide *o)
{
    s32 i = 0;
    do {
        sub_020075bc(sub_02032ba4(i), &o->data->entries[i], 0x44);
        i++;
    } while (i < 0x1f5);
}

/* ---- text windows ---- */

void func_ov07_022A2EC0(void)
{
    sub_0204f4a4(4);
    sub_0204ef08(1, 4, 0xe);
    sub_0204f4a4(3);
    sub_0204ef08(2, 3, 0xe);
    sub_0204f4a4(5);
    sub_0204edbc(1, 5, 0xe);
    sub_0204f4a4(6);
    sub_0204edbc(3, 6, 0xe);
}

void func_ov07_022A2F28(void)
{
    sub_0204f4a4(3);
    sub_0204f4a4(6);
}

void func_ov07_022A2F40(Guide *o)
{
    Window *q;
    u16 *r;
    void *p;
    u32 v;

    if ((u16)(data_022A4890[o->top + o->row] + 2) <= 1) {
        return;
    }
    func_ov07_022A30C4();
    r = sub_0203d734(((s16 *)data_022A4890)[o->top + o->row]);
    q = &sWin_022A49F8;
    sWin_022A49F8.h4 = 2;
    sWin_022A49F8.firstTile = 1;
    sWin_022A49F8.color = 1;
    sWin_022A49F8.width = 0x1c;
    sWin_022A49F8.height = 2;
    p = sub_020c6d68(g_0218EA0C, 0x700, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->tiles = p;
    p = sub_020c6d68(g_0218EA0C, 0x70, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->map = p;
    sub_0207ee30(q->tiles);
    sub_0207ee30(q->map);
    q->id = 1;
    sub_02051330(q);
    sub_02052a0c(q, r, 0, 0x270f);
    sub_020525b0(q, 2, 1, o->win60);
}

void func_ov07_022A30C4(void)
{
    if (sWin_022A49F8.width != 0 && sWin_022A49F8.height != 0) {
        sub_02051bc4(&sWin_022A49F8);
        __clear(&sWin_022A49F8, sizeof(sWin_022A49F8));
    }
}

void func_ov07_022A3114(Guide *o)
{
    Window *q;
    u16 *r;
    void *p;
    u32 v;

    if ((u16)(data_022A4890[o->top + o->row] + 2) <= 1) {
        return;
    }
    func_ov07_022A3298();
    r = sub_0203d720(((s16 *)data_022A4890)[o->top + o->row]);
    q = &sWin_022A49D0;
    sWin_022A49D0.h4 = 2;
    sWin_022A49D0.firstTile = 1;
    sWin_022A49D0.color = 1;
    sWin_022A49D0.width = 0xa;
    sWin_022A49D0.height = 2;
    p = sub_020c6d68(g_0218EA0C, 0x280, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->tiles = p;
    p = sub_020c6d68(g_0218EA0C, 0x28, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->map = p;
    sub_0207ee30(q->tiles);
    sub_0207ee30(q->map);
    q->id = 1;
    sub_02051330(q);
    sub_02052a0c(q, r, 0, 0x270f);
    sub_020525b0(q, 3, 1, o->win62);
}

void func_ov07_022A3298(void)
{
    if (sWin_022A49D0.width != 0 && sWin_022A49D0.height != 0) {
        sub_02051bc4(&sWin_022A49D0);
        __clear(&sWin_022A49D0, sizeof(sWin_022A49D0));
    }
}

void func_ov07_022A32E8(void)
{
    sub_0203d43c();
}

void func_ov07_022A32F4(void)
{
    sub_0203d524();
}

void func_ov07_022A3300(Guide *o)
{
    Window *q;
    u16 *r;
    void *p;
    u32 v;

    if ((u16)(data_022A4890[o->top + o->row] + 2) <= 1) {
        return;
    }
    func_ov07_022A349C();
    r = sub_0203d4d0(0x18, ((s16 *)data_022A4890)[o->top + o->row], 0x64);
    q = &sWin_022A49A8;
    sWin_022A49A8.h4 = 2;
    sWin_022A49A8.firstTile = sWin_022A49F8.width * sWin_022A49F8.height + 1;
    sWin_022A49A8.color = 2;
    sWin_022A49A8.width = 0x1c;
    sWin_022A49A8.height = 0xc;
    p = sub_020c6d68(g_0218EA0C, 0x2b80, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->tiles = p;
    p = sub_020c6d68(g_0218EA0C, 0x2b8, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->map = p;
    sub_0207ee30(q->tiles);
    sub_0207ee30(q->map);
    q->id = 0x85;
    sub_02051330(q);
    sub_02052a0c(q, r, 0, 0x270f);
    sub_020525b0(q, 1, 3, o->win60);
}

void func_ov07_022A349C(void)
{
    if (sWin_022A49A8.width != 0 && sWin_022A49A8.height != 0) {
        sub_02051bc4(&sWin_022A49A8);
        __clear(&sWin_022A49A8, sizeof(sWin_022A49A8));
    }
}

void func_ov07_022A34EC(Guide *o)
{
    Window *q;
    u16 *r;
    void *p;
    u32 v;

    func_ov07_022A3678();
    r = sub_0203d714(&g_020EF258, 0);
    sWin_022A4A20.h4 = 2;
    sWin_022A4A20.firstTile = 1;
    sWin_022A4A20.color = 2;
    sWin_022A4A20.width = 0xd;
    sWin_022A4A20.height = 0x10;
    q = &sWin_022A4A20;
    p = sub_020c6d68(g_0218EA0C, sWin_022A4A20.width * sWin_022A4A20.height * 32, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->tiles = p;
    p = sub_020c6d68(g_0218EA0C, q->width * q->height * 2, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->map = p;
    sub_0207ee30(q->tiles);
    sub_0207ee30(q->map);
    q->id = 9;
    sub_02051330(q);
    sub_0203dbac(0, o->h80, 3);
    sub_0203dbac(1, 0x18d, 3);
    sub_0203dbac(2, o->h82, 3);
    sub_0203dbac(3, 0x18d, 3);
    sub_02052e08(q, r);
    sub_020525b0(q, 0, 1, o->win5f);
}

void func_ov07_022A3678(void)
{
    if (sWin_022A4A20.width != 0 && sWin_022A4A20.height != 0) {
        sub_02051bc4(&sWin_022A4A20);
        __clear(&sWin_022A4A20, sizeof(sWin_022A4A20));
    }
}

void func_ov07_022A36C8(Guide *o)
{
    func_ov07_022A36E8();
    sub_020529ac();
    func_ov07_022A34EC(o);
    sub_020529c4();
}

void func_ov07_022A36E8(void)
{
    s32 i;
    Window *s;

    func_ov07_022A3678();
    i = 0;
    s = data_022A4AC0;
    for (; i < 4; i++) {
        if (s->width != 0 && s->height != 0) {
            sub_02051bc4(s);
            sub_0201a154(s, 0, 0x28);
        }
        s++;
    }
}

void func_ov07_022A3744(Guide *o)
{
    u16 no;
    Entry *e;
    u16 *x;

    no = data_022A4890[o->top + o->row];
    e = func_ov07_022A2E4C(no);
    func_ov07_022A3950();
    x = sub_0203d714(&g_020F0DAC, e->b39);
    sub_02051724(o->win60, 0x13, 5, 10, 2, x, sWin_022A49F8.width * sWin_022A49F8.height + 1 + 0x10000, 2, 0x88);
    if (sub_020330f0(e->id) == 0) {
        x = sub_0203d714(&g_020EF31C, 6);
    } else if (sub_02033244(e->id) == 0) {
        x = (u16 *)g_021357C8.name;
    } else {
        x = sub_0203d714(&g_020EF31C, 5);
    }
    sub_02051724(o->win60, 0x13, 9, 10, 2, x, sWin_022A49F8.width * sWin_022A49F8.height + 0x15 + 0x10000, 2, 0x88);
    sub_0203d86c(g_021357C8.species[no].a, 3, data_022A4940[0], 0);
    sub_02051724(o->win60, 0x1a, 0xb, 3, 2, data_022A4940[0], sWin_022A49F8.width * sWin_022A49F8.height + 0x29 + 0x10000, 2, 0x80);
    sub_0203d86c(g_021357C8.species[no].b, 3, data_022A4940[1], 0);
    sub_02051724(o->win60, 0x1a, 0xd, 3, 2, data_022A4940[1], sWin_022A49F8.width * sWin_022A49F8.height + 0x2f + 0x10000, 2, 0x80);
}

void func_ov07_022A3950(void)
{
    if (sWin_022A4980.width != 0 && sWin_022A4980.height != 0) {
        sub_02051bc4(&sWin_022A4980);
        __clear(&sWin_022A4980, sizeof(sWin_022A4980));
    }
    if (sWin_022A4A98.width != 0 && sWin_022A4A98.height != 0) {
        sub_02051bc4(&sWin_022A4A98);
        __clear(&sWin_022A4A98, sizeof(sWin_022A4A98));
    }
    if (sWin_022A4A70.width != 0 && sWin_022A4A70.height != 0) {
        sub_02051bc4(&sWin_022A4A70);
        __clear(&sWin_022A4A70, sizeof(sWin_022A4A70));
    }
    if (sWin_022A4A48.width != 0 && sWin_022A4A48.height != 0) {
        sub_02051bc4(&sWin_022A4A48);
        __clear(&sWin_022A4A48, sizeof(sWin_022A4A48));
    }
}

/* ---- sprites of the menu and of the numbers ---- */

void func_ov07_022A3A70(void)
{
    sub_0207a6a4(0x248, 0x118, 0x40, 6, 0, 6);
    sub_0207a6a4(0x249, 0x118, 0x50, 6, 0, 7);
    sub_0207a6a4(0x24a, 0x118, 0x60, 6, 0, 8);
    sub_0207a6a4(0x24b, 0x118, 0x70, 6, 0, 9);
}

void func_ov07_022A3B10(void)
{
    sub_0207ac54(6);
    sub_0207ac54(7);
    sub_0207ac54(8);
    sub_0207ac54(9);
}

void func_ov07_022A3B38(void)
{
    sub_0207a7f0(0x24d, 0x80, 0x38, 2, 0, 3);
    sub_0207a7f0(0x24e, 0x80, 0x58, 2, 0, 4);
    sub_0207a7f0(0x24f, 0x80, 0x78, 2, 0, 5);
    sub_0207a7f0(0x250, 0x80, 0x88, 2, 0, 6);
    sub_0207a7f0(0x251, 0x58, 0xa0, 2, 0, 7);
    sub_0207a7f0(0x253, 0xc6, 0x98, 3, 0, 8);
    sub_0207a7f0(0x253, 0xb0, 0x98, 3, 0, 9);
    sub_0207a7f0(0x253, 0x9a, 0x98, 3, 0, 10);
    sub_0207a7f0(0x252, 0xdc, 0x98, 3, 0, 11);
    sub_0207c250(3, 0x10);
    sub_0207c250(4, 0x10);
    sub_0207c250(5, 0x10);
    sub_0207c250(6, 0x10);
    sub_0207c250(7, 0x10);
    sub_0207c250(8, 0x10);
    sub_0207c250(9, 0x10);
    sub_0207c250(10, 0x10);
    sub_0207c250(11, 0x10);
}

void func_ov07_022A3D04(void)
{
    sub_0207c2bc(3, 0x10);
    sub_0207c2bc(4, 0x10);
    sub_0207c2bc(5, 0x10);
    sub_0207c2bc(6, 0x10);
    sub_0207c2bc(7, 0x10);
    sub_0207c2bc(8, 0x10);
    sub_0207c2bc(9, 0x10);
    sub_0207c2bc(10, 0x10);
    sub_0207c2bc(11, 0x10);
}

void func_ov07_022A3D78(void)
{
    sub_0207c250(3, 0x10);
    sub_0207c250(4, 0x10);
    sub_0207c250(5, 0x10);
    sub_0207c250(6, 0x10);
    sub_0207c250(7, 0x10);
    sub_0207c250(8, 0x10);
    sub_0207c250(9, 0x10);
    sub_0207c250(10, 0x10);
    sub_0207c250(11, 0x10);
}

/* the three digits of a number */
void func_ov07_022A3DEC(Guide *o)
{
    SpeciesCount *e = &g_021357C8.species[data_022A4890[o->top + o->row]];
    s32 k = e->c;
    sub_0207c078(8, (s8)(k % 10), -1);
    sub_0207c078(9, (s8)((k % 100) / 10), -1);
    sub_0207c078(10, (s8)((k % 1000) / 100), -1);
}

static inline u8 SlideIn(s32 id)
{
    u8 d = 0;
    Sprite *s = sub_0207c2f4(id);

    s->x -= 0x10;
    if (s->x <= 0x98) {
        s->x = 0x98;
        d |= 1;
    }
    return d;
}

/* The menu slides in, one line after the other. 1 = all in place */
u8 func_ov07_022A3EE4(void)
{
    u8 a = 0;

    if (SlideIn(6) == 1) {
        a |= 1;
    }
    if (a & 1) {
        if (SlideIn(7) == 1) {
            a |= 2;
        }
    }
    if (a & 2) {
        if (SlideIn(8) == 1) {
            a |= 4;
        }
    }
    if (a & 4) {
        if (SlideIn(9) == 1) {
            a |= 8;
        }
    }
    return a == 0xf;
}

/* ---- values that move ---- */

void func_ov07_022A4018(s32 i, s16 *value, s16 target, s16 step)
{
    data_022A4920[i] = value;
    data_022A48B0[i] = target;
    data_022A48A0[i] = step;
}

/* one step; 1 = the value has reached its target */
s32 func_ov07_022A4048(s32 i)
{
    *data_022A4920[i] += data_022A48A0[i];
    if (data_022A48A0[i] > 0) {
        if (*data_022A4920[i] >= data_022A48B0[i]) {
            *data_022A4920[i] = data_022A48B0[i];
            return 1;
        }
    } else if (data_022A48A0[i] < 0) {
        if (*data_022A4920[i] <= data_022A48B0[i]) {
            *data_022A4920[i] = data_022A48B0[i];
            return 1;
        }
    } else {
        *data_022A4920[i] = data_022A48B0[i];
        return 1;
    }
    return 0;
}

/* writes the number of a row; 0xfffe and 0xffff = "---" */
void func_ov07_022A40F0(u16 no, s16 x, s16 y, s16 tile, u8 win)
{
    Window o;
    u16 *p;
    void *t1;
    void *t2;
    u32 m;

    p = sub_0204a05c(10);
    p[0] = 0xd;
    if ((u16)(no + 2) <= 1) {
        p[3] = 0;
        p[2] = 0;
        p[1] = 0;
        p[4] = 0xffff;
    } else {
        sub_0203d86c(no, 3, p + 1, 1);
    }
    sub_020529ac();
    o.h4 = 2;
    o.firstTile = tile + 1;
    o.color = 3;
    o.width = 4;
    o.height = 2;
    t1 = sub_020c6d68(g_0218EA0C, 0x100, -8);
    if (t1 != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        m = sub_020807f4();
        if (m <= g_0218EA10) {
            m = g_0218EA10;
        }
        g_0218EA10 = m;
    }
    o.tiles = t1;
    t2 = sub_020c6d68(g_0218EA0C, 0x10, -8);
    if (t2 != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        m = sub_020807f4();
        if (m <= g_0218EA10) {
            m = g_0218EA10;
        }
        g_0218EA10 = m;
    }
    o.map = t2;
    sub_0207ee30(o.tiles);
    sub_0207ee30(o.map);
    o.id = 0;
    sub_02051330(&o);
    sub_02052a0c(&o, p, 0, 0x270f);
    sub_020525b0(&o, x, y, win);
    sub_020529c4();
    if (o.width != 0 && o.height != 0) {
        sub_02051bc4(&o);
        __clear(&o, sizeof(o));
    }
}
