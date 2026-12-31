/* Merged source file: arm9 0x020498A0-0x0204D87C, 171 functions, with the file's own variables.
 * (: 020497B0, 02049800, 02049864 and 02049880 went to arm9_0203e12c: they read the script threads.)
 * The display: layers, priorities, the queue of copies to video memory, background screens, the stacks of video memory, the
 * sound task and the palettes with their effects (Digimon World DS: display.c, bg_layers.c, palette_*.c).
 *   .rodata 0x0211811C  .data 0x0211E0E8-0x0211E118  .bss 0x0214C320-0x021699E4
 * Needs -ipa file: the .bss is one list sorted by size, and the ROM reaches all of it from the address of its start. */
#include "types.h"
#include "nitro_hwreg.h"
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
#include "shared/globals_e.h"
#include "shared/globals_g.h"
#include "shared/arm9_args.h"

/* A copy to video memory that waits for the next vertical blank. */
typedef struct VramTransfer {
    const void *src;
    void *dst;
    u16 size;
    u16 unitBits;           /* 0x20 or 0x10 */
} VramTransfer;

/* What 0x02049F5C puts into the queue. */
typedef struct VramRequest {
    u16 flags;              /* 0x00: 1 = rows of tiles, 2 = the source is not flushed */
    const void *src;        /* 0x04 */
    void *dst;              /* 0x08 */
    s16 dstTile;            /* 0x0c */
    u16 unkE;
    u16 rowSize;            /* 0x10 */
    u16 rows;               /* 0x12 */
    u16 size;               /* 0x14 */
} VramRequest;

typedef struct BgOffset {
    s16 x;
    s16 y;
} BgOffset;

/* A stack of places in the video memory of one background layer. [0]: how many were taken; [1]: the start; from [2]: the
 * place behind each one taken. The ROM counts from [0] (0x0204B84C), so it is one array. */
typedef struct VramStack {
    s16 a[0x41];
} VramStack;

/* The parts of the graphics files that this file reads. */
typedef struct PaletteData {
    u8 pad0[0xc];
    void *data;             /* 0x0c */
} PaletteData;

typedef struct CharacterData {
    u8 pad0[4];
    s32 format;             /* 0x04: 3 = 16 colors, 4 = 256 colors */
    u8 pad8[8];
    u32 size;               /* 0x10 */
    void *data;             /* 0x14 */
} CharacterData;

typedef struct ScreenData {
    u16 width;              /* pixels */
    u16 height;
    u8 pad4[8];
    u16 data[2];            /* 0x0c: the tiles start here */
} ScreenData;

/* The files of one background and what was unpacked from them. */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    PaletteData *palette;   /* 0x0c */
    CharacterData *chars;   /* 0x10 */
    ScreenData *screen;     /* 0x14 */
} BgGraphics;

/* A part of a screen that is copied to a background layer. */
typedef struct ScreenCopy {
    u8 bg;                  /* 0x00 */
    s16 firstTile;          /* 0x02 */
    u16 palette;            /* 0x04 */
    s16 x;                  /* 0x06 */
    s16 y;                  /* 0x08 */
    s16 srcX;               /* 0x0a */
    s16 srcY;               /* 0x0c */
    s16 w;                  /* 0x0e */
    s16 h;                  /* 0x10 */
    u16 *src;               /* 0x14 */
    s16 srcW;               /* 0x18 */
    s16 srcH;               /* 0x1a */
} ScreenCopy;

/* The whole background: palette, characters and screen; each part may be 0. */
typedef struct BgLoad {
    u8 bg;                  /* 0x00 */
    s16 firstTile;          /* 0x02 */
    s8 palette;             /* 0x04 */
    s8 paletteCount;        /* 0x05 */
    s16 x;                  /* 0x06 */
    s16 y;                  /* 0x08 */
    s16 w;                  /* 0x0a */
    s16 h;                  /* 0x0c */
    s16 srcX;               /* 0x0e */
    s16 srcY;               /* 0x10 */
    PaletteData *colors;    /* 0x14 */
    CharacterData *chars;   /* 0x18 */
    ScreenData *screen;     /* 0x1c */
} BgLoad;

/* The sound task: music and one effect beside it. */
typedef struct SoundTask {
    u8 pad0[0x14];
    s32 id;                 /* 0x14 */
    u8 pad18[4];
    s16 state;              /* 0x1c */
    s16 bgm;                /* 0x1e: -1 = none */
    s16 nextBgm;            /* 0x20: -1 = none, -2 = stop */
    s16 sound;              /* 0x22 */
    s16 nextSound;          /* 0x24 */
    s16 soundGroup;         /* 0x26 */
    s16 fadeTimer;          /* 0x28 */
    s16 fadeFrames;         /* 0x2a */
    s32 baseLevel;          /* 0x2c: levels of the sound heap */
    s32 soundLevel;         /* 0x30 */
    s32 bgmLevel;           /* 0x34 */
    s32 pauseFlag;          /* 0x38 */
    s32 bgmHandle;          /* 0x3c */
    s32 soundHandle;        /* 0x40 */
    s32 groupHandle;        /* 0x44 */
} SoundTask;

/* All colors of one screen: 0x100 background, 0x800 extended, 0x100 object, 0x800 extended. */
typedef struct PaletteSet {
    u16 colors[0x1200];     /* 0x0000: as shown */
    u16 target[0x1200];     /* 0x2400: where a blink goes to */
    u16 base[0x1200];       /* 0x4800: as loaded */
    u16 dirty;              /* 0x6c00: 1 = standard, 2 = extended colors changed, 4 = locked */
} PaletteSet;

typedef struct PaletteEffect {
    u8 kind;                /* 0x00: 0 = free, bit 7 = paused */
    s8 interval;            /* 0x01 */
    s8 wait;                /* 0x02 */
    s32 times;              /* 0x04 */
    s16 start;              /* 0x08 */
    s16 count;              /* 0x0a */
    u16 *colors;            /* 0x0c */
    s16 stepR;              /* 0x10 */
    s16 stepG;              /* 0x12 */
    s16 stepB;              /* 0x14 */
} PaletteEffect;

/* The control register of a background layer. */
typedef struct {
    u16 lo : 7;
    u16 big : 1;
    u16 hi : 8;
} Bg4084;
typedef struct {
    u16 lo : 14;
    u16 sz : 2;
} B0204A528;

/* Sound group per sound, 0 = none. */
const u8 D_0211811C[0xb8] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 27, 28, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 36, 37, 37, 37, 37, 53, 29, 37, 54, 37, 37, 37,
    37, 37, 37, 37, 36, 37, 37, 35, 55, 40, 36, 45, 37, 56, 57, 36,
    36, 36, 31, 43, 37, 31, 37, 58, 40, 59, 50, 60, 50, 36, 37, 44,
    48, 36, 47, 47, 46, 42, 35, 35, 32, 36, 36, 49, 35, 35, 43, 39,
    35, 30, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
    14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 0, 25, 26, 0, 0,
    0, 0, 0, 0, 0, 0, 51, 0, 0, 0, 0, 0, 52, 0, 61, 62,
    63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78,
    79, 80, 81, 82, 83, 84, 85, 0,
};

/* Tiles per screen size, and where the blocks of 32 x 32 tiles behind the first one start (0, right, below, both). */
BgOffset D_0211E0E8[4] = { { 0x20, 0x20 }, { 0x40, 0x20 }, { 0x20, 0x40 }, { 0x40, 0x40 } };
s16 D_0211E0F8[4][4] = { { 0, 0, 0, 0 }, { 0, 0x800, 0, 0x800 }, { 0, 0, 0x800, 0x800 }, { 0, 0x800, 0x1000, 0x1800 } };

/* The compiler sorts these by size (-ipa file); the order inside one size follows from the order here. */
u8 D_0214C322;                          /* layers of the main screen */
u8 D_0214C320;                          /* layers of the sub screen */
u8 D_0214C321;                          /* 1 = the display is set up */
u16 D_0214C324;                         /* flags */
u8 *D_0214C330;                         /* lowest used byte of the data behind the queue */
VramTransfer *D_0214C328;               /* end of the queue */
s32 D_0214C32C;                         /* number of callbacks */
s32 D_0214C334;                         /* id of the sound task */
BgOffset D_0214C358[4];                 /* main screen */
s32 D_0214C348[4];                      /* priorities, main screen */
s32 D_0214C338[4];                      /* priorities, sub screen */
BgOffset D_0214C368[4];                 /* sub screen */
void (*D_0214C3F8[0x20])(s32);          /* called at the next vertical blank */
s32 D_0214C378[0x20];                   /* their arguments */
PaletteEffect D_0214C480[0x10] __attribute__((aligned(32))); /* sub screen */
PaletteEffect D_0214C600[0x10] __attribute__((aligned(32))); /* main screen */
VramStack D_0214CF1E[5];                /* main screen, from the bottom */
VramStack D_0214CC94[5];                /* sub screen, from the bottom */
VramStack D_0214CA0A[5];                /* main screen, from the top */
VramStack D_0214C780[5];                /* sub screen, from the top */
PaletteSet D_02153DE0 __attribute__((aligned(32))); /* sub screen */
PaletteSet D_0214D1C0 __attribute__((aligned(32))); /* main screen */
/* The queue of copies from the front, the data they copy from the end: 0xf000 bytes. */
VramTransfer D_0215A9E4[0x1400];

extern void sub_02080be0(void);         /* task: touch screen */

void func_arm9_02049938(void);
void func_arm9_020499B0(void);
void func_arm9_02049A70(void);
void func_arm9_02049A98(s32 parameter);
void func_arm9_02049AB4(void);
void func_arm9_02049B14(void);
void func_arm9_02049B38(void (*f)(s32), s32 a);
void func_arm9_02049BE8(void);
void func_arm9_02049C2C(void);
void func_arm9_02049C7C(void);
void func_arm9_02049CC8(void);
void func_arm9_02049D1C(void);
void func_arm9_02049D6C(void);
void func_arm9_02049D94(s32 bg0, s32 bg1, s32 bg2, s32 bg3);
void func_arm9_02049DC0(void);
void func_arm9_02049E24(s32 bg0, s32 bg1, s32 bg2, s32 bg3);
void func_arm9_02049E50(void);
void func_arm9_02049EB4(void);
void func_arm9_02049ED8(void);
u16 *func_arm9_0204A440(ScreenCopy *p);
u16 *func_arm9_0204A470(ScreenCopy *p);
void *func_arm9_0204A4A0(u8 n);
void *func_arm9_0204A4E4(u8 n);
s16 func_arm9_0204A528(u8 n);
s16 func_arm9_0204A5D0(u8 n);
u16 *func_arm9_0204A678(ScreenCopy *o, u8 *p2, s16 t);
void func_arm9_0204AA28(Rect16 *r, s16 idx);
void func_arm9_0204AB0C(u8 a, s16 b, s16 c, s16 d, s16 e, u16 *f);
void func_arm9_0204AB60(u8 a, s16 b, s16 c, s16 d, s16 e, u16 *f);
void func_arm9_0204ABB4(s16 x, s16 y, s16 w, s16 rows, u16 *dst, u8 *off, s16 key);
u16 *func_arm9_0204AD28(s16 a, s16 b, s16 c, s16 d, ScreenCopy *q);
void func_arm9_0204ADD4(s16 a, s16 b, s16 c, s16 d, s16 e, void *f, void *g, s16 h, u16 i);
void func_arm9_0204AE50(Rect16 r, s16 a, u8 *fb, s16 p5, s16 p6, s16 p7, u16 *dst, s16 p9, u16 col);
s32 func_arm9_0204B078(s16 i, s16 x, s16 y);
s32 func_arm9_0204B0D0(s16 i, s16 x, s16 y, s32 w);
u16 *func_arm9_0204B12C(BgLoad *load);
u16 *func_arm9_0204B158(BgLoad *load);
u16 *func_arm9_0204B294(BgLoad *p);
u16 *func_arm9_0204B37C(BgLoad *p);
void func_arm9_0204B464(void);
void func_arm9_0204B4AC(void);
void func_arm9_0204B7AC(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void func_arm9_0204B7FC(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
s16 func_arm9_0204B8E4(u8 i, s32 d);
s16 func_arm9_0204B90C(u8 i, s32 d);
void func_arm9_0204BC9C(void);
void func_arm9_0204BD40(SoundTask *p);
void func_arm9_0204BE10(SoundTask *p);
void func_arm9_0204BFC4();
void func_arm9_0204BFE4(s32 a);
void func_arm9_0204C058(void);
void func_arm9_0204C0A8(void);
void func_arm9_0204C114(void);
void func_arm9_0204C158(void);
void func_arm9_0204C274(void);
void func_arm9_0204C2BC(PaletteSet *a, PaletteEffect *p);
s32 func_arm9_0204C584(u16 *pal, PaletteEffect *f);
void func_arm9_0204C6AC(void);
void func_arm9_0204CBA0(s32 a, s32 b, const void *c);
void func_arm9_0204CBB4(s32 a, s32 b, const void *c);
void func_arm9_0204CBC8(s32 a, s32 n, const void *src, PaletteSet *set);
void func_arm9_0204CC5C(s16 a, PaletteSet *p);
s32 func_arm9_0204CE0C(s32 a, s32 b, u16 *c, s32 d, s16 e);
s32 func_arm9_0204CE60(s32 a, s32 b, u16 *c, s32 d, s16 e);
s32 func_arm9_0204CEB4(s16 a, s16 b, u16 *c, s32 d, s16 e, PaletteEffect *base);
s32 func_arm9_0204CF78(s32 a);
s32 func_arm9_0204CF8C(s32 a);
s32 func_arm9_0204CFA0(s32 a, PaletteEffect *b);
void func_arm9_0204D058(s32 a, PaletteEffect *b);
void func_arm9_0204D0BC(s32 a, PaletteEffect *p);
void func_arm9_0204D130(s32 i, PaletteEffect *base);
s32 func_arm9_0204D1E0(s32 a, s32 b, s8 c, s32 d, s32 e, PaletteEffect *p);
void func_arm9_0204D2A0(PaletteSet *a, PaletteEffect *s);
void func_arm9_0204D36C(PaletteSet *base, PaletteEffect *c);
void func_arm9_0204D458(s32 a, PaletteEffect *b);
s32 func_arm9_0204D500(s32 a, s32 b, s8 c, s32 d, s16 e, PaletteEffect *t);
s32 func_arm9_0204D670(s16 a, s16 b, s32 c, s32 d, s16 e, s16 f, s16 g, PaletteSet *h, PaletteEffect *p);
void func_arm9_0204D760(PaletteSet *param_1, PaletteEffect *param_2);
s32 func_arm9_0204D788(PaletteEffect *param_1);
s32 func_arm9_0204D7B0(PaletteEffect *base);
u16 *func_arm9_0204D81C(s32 i);
u16 *func_arm9_0204D82C(s32 i);
u16 *func_arm9_0204D83C(s32 i);
u16 *func_arm9_0204D84C(s32 i);
u16 *func_arm9_0204D85C(s32 i);
u16 *func_arm9_0204D86C(s32 i);

/* 0x020498A0 */
void func_arm9_020498A0(void)
{
    u8 *q;
    D_0214C324 = 0;
    func_arm9_02049A70();
    func_arm9_02049AB4();
    func_arm9_020499B0();
    sub_02081110();
    sub_02082320(sub_02080be0, 2);
    q = sub_02082320(func_arm9_02049938, 0xf00d);
    *(s32 *)(q + 0x1c) = 0;
    func_arm9_02049EB4();
    func_arm9_0204B464();
    func_arm9_0204C0A8();
    func_arm9_02049D94(0, 1, 2, 3);
    func_arm9_02049E24(0, 1, 2, 3);
    D_0214C32C = 0;
    func_arm9_02049B14();
}

/* 0x02049938 */
void func_arm9_02049938(void)
{
    if (((s32 *)sub_0208245c())[7] == 0) {
        func_arm9_0204C6AC();
        func_arm9_02049ED8();
        func_arm9_0204B4AC();
        while (D_0214C32C > 0) {
            D_0214C32C--;
            D_0214C3F8[D_0214C32C](D_0214C378[D_0214C32C]);
        }
    }
    sub_02082090(0xffff);
}

/* 0x020499B0 */
void func_arm9_020499B0(void) {
    volatile u16 *p = (volatile u16 *)REG_BG0CNT_ADDR;
    volatile u16 *q = (volatile u16 *)REG_DB_BG1CNT_ADDR;
    p[0] = p[0] & ~3;
    p[1] = (p[1] & ~3) | 1;
    p[2] = (p[2] & ~3) | 2;
    p[3] = (p[3] & ~3) | 3;
    reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~3;
    q[0] = (q[0] & ~3) | 1;
    q[1] = (q[1] & ~3) | 2;
    q[2] = (q[2] & ~3) | 3;
}

/* 0x02049A40 */
void func_arm9_02049A40(void) {
    D_0214C324 |= 0x100;
}

/* 0x02049A58 */
void func_arm9_02049A58(void) { D_0214C324 = D_0214C324 | 2; }

/* 0x02049A70 */
void func_arm9_02049A70(void) { D_0214C324 = D_0214C324 & ~2; }

/* 0x02049A88 */
void func_arm9_02049A88(void)
{
    func_arm9_02049A98(2);
}

/* 0x02049A98 */
void func_arm9_02049A98(s32 parameter)
{
    sub_02006c28(parameter);
}

/* 0x02049AA4 */
u32 func_arm9_02049AA4(void)
{
    return *(u32 *)0x027FFC20;
}

/* 0x02049AB4 */
void func_arm9_02049AB4(void) { D_0214C324 = D_0214C324 | 4; }

/* 0x02049ACC */
void func_arm9_02049ACC(void) { D_0214C324 = D_0214C324 & ~4; }

/* 0x02049AE4 */
void func_arm9_02049AE4(void) { D_0214C324 = D_0214C324 | 0x80; }

/* 0x02049AFC */
void func_arm9_02049AFC(void) { D_0214C324 = D_0214C324 & ~0x80; }

/* 0x02049B14 */
void func_arm9_02049B14(void)
{
    D_0214C321 = 1;
}

/* 0x02049B28 */
void func_arm9_02049B28(void *a)
{
    func_arm9_02049B38(a, 0);
}

/* 0x02049B38 */
void func_arm9_02049B38(void (*f)(s32), s32 a)
{
    s32 i;

    if (D_0214C32C >= 0x20) {
        sub_02006fdc();
    }
    for (i = 0; i < D_0214C32C; i++) {
        if (D_0214C3F8[i] == f) {
            D_0214C3F8[i] = f;
            D_0214C378[i] = a;
            return;
        }
    }
    D_0214C3F8[D_0214C32C] = f;
    D_0214C378[D_0214C32C] = a;
    D_0214C32C++;
}

/* 0x02049BC8 */
void func_arm9_02049BC8(u8 v)
{
    D_0214C322 = v;
    func_arm9_02049B28(func_arm9_02049BE8);
}

/* 0x02049BE8 */
void func_arm9_02049BE8(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (D_0214C322 << 8);
}

/* 0x02049C0C */
void func_arm9_02049C0C(u8 v)
{
    D_0214C320 = v;
    func_arm9_02049B28(func_arm9_02049C2C);
}

/* 0x02049C2C */
void func_arm9_02049C2C(void)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (D_0214C320 << 8);
}

/* 0x02049C54 */
void func_arm9_02049C54(u8 m)
{
    D_0214C322 |= m;
    func_arm9_02049B28(func_arm9_02049C7C);
}

/* 0x02049C7C */
void func_arm9_02049C7C(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (D_0214C322 << 8);
}

/* 0x02049CA0 */
void func_arm9_02049CA0(u8 m)
{
    D_0214C320 |= m;
    func_arm9_02049B28(func_arm9_02049CC8);
}

/* 0x02049CC8 */
void func_arm9_02049CC8(void)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (D_0214C320 << 8);
}

/* 0x02049CF0 */
void func_arm9_02049CF0(u8 m)
{
    D_0214C322 &= ~m;
    func_arm9_02049B28(func_arm9_02049D1C);
}

/* 0x02049D1C */
void func_arm9_02049D1C(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (D_0214C322 << 8);
}

/* 0x02049D40 */
void func_arm9_02049D40(u8 m)
{
    D_0214C320 &= ~m;
    func_arm9_02049B28(func_arm9_02049D6C);
}

/* 0x02049D6C */
void func_arm9_02049D6C(void)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (D_0214C320 << 8);
}

/* 0x02049D94 */
void func_arm9_02049D94(s32 bg0, s32 bg1, s32 bg2, s32 bg3)
{
    D_0214C348[0] = bg0;
    D_0214C348[1] = bg1;
    D_0214C348[2] = bg2;
    D_0214C348[3] = bg3;
    func_arm9_02049B28(func_arm9_02049DC0);
}

/* 0x02049DC0 */
void func_arm9_02049DC0(void)
{
    volatile u16 *r = (volatile u16 *)REG_BG0CNT_ADDR;

    r[0] = (r[0] & ~3) | D_0214C348[0];
    r[1] = (r[1] & ~3) | D_0214C348[1];
    r[2] = (r[2] & ~3) | D_0214C348[2];
    r[3] = (r[3] & ~3) | D_0214C348[3];
}

/* 0x02049E24 */
void func_arm9_02049E24(s32 bg0, s32 bg1, s32 bg2, s32 bg3)
{
    D_0214C338[0] = bg0;
    D_0214C338[1] = bg1;
    D_0214C338[2] = bg2;
    D_0214C338[3] = bg3;
    func_arm9_02049B28(func_arm9_02049E50);
}

/* 0x02049E50 */
void func_arm9_02049E50(void)
{
    volatile u16 *r = (volatile u16 *)REG_DB_BG0CNT_ADDR;

    r[0] = (r[0] & ~3) | D_0214C338[0];
    r[1] = (r[1] & ~3) | D_0214C338[1];
    r[2] = (r[2] & ~3) | D_0214C338[2];
    r[3] = (r[3] & ~3) | D_0214C338[3];
}

/* 0x02049EB4 */
void func_arm9_02049EB4(void) {
    D_0214C328 = D_0215A9E4;
    D_0214C330 = (u8 *)&D_0215A9E4[0x1400];
}

/* 0x02049ED8 */
void func_arm9_02049ED8(void)
{
    VramTransfer *p;
    p = D_0215A9E4;
    if (D_0214C328 == p)
        return;
    if (p < D_0214C328) {
        do {
            if (p->unitBits == 0x20) {
                sub_020075bc(p->src, p->dst, p->size);
            } else if (p->unitBits == 0x10) {
                sub_020075bc(p->src, p->dst, p->size);
            }
            p++;
        } while (p < D_0214C328);
    }
    D_0214C328 = D_0215A9E4;
    D_0214C330 = (u8 *)&D_0215A9E4[0x1400];
}

/* 0x02049F5C */
void func_arm9_02049F5C(VramRequest *p)
{
    VramTransfer *q = D_0214C328;
    u32 n;
    if (p->flags & 1) {
        const u8 *a = p->src;
        u8 *b = p->dst;
        u32 i = 0;
        n = p->rowSize * p->rows;
        for (i = 0; i < p->rows; ) {
            {
                u16 w;
                q->src = a + i * 0x40;
                q->dst = b + ((p->dstTile + i * 0x20) * 2);
                w = p->rowSize;
                i++;
                q->size = w;
                if ((w | ((u32)q->src | (u32)q->dst)) & 3) {
                    q->unitBits = 0x10;
                } else {
                    q->unitBits = 0x20;
                }
                q++;
                i &= 0xffff;
            }
        }
        D_0214C328 = q;
    } else {
        u16 w = p->size;
        n = w;
        q->src = p->src;
        q->dst = p->dst;
        q->size = w;
        if ((w | ((u32)q->src | (u32)q->dst)) & 3) {
            q->unitBits = 0x10;
        } else {
            q->unitBits = 0x20;
        }
        D_0214C328 = q + 1;
    }
    if ((p->flags & 2) == 0) {
        sub_02005ce4(p->src, n);
    }
}

/* 0x0204A05C */
void *func_arm9_0204A05C(s32 param_1)
{
    D_0214C330 = D_0214C330 - (param_1 / 4 + 1) * 4;
    return D_0214C330;
}

/* 0x0204A084 */
s32 func_arm9_0204A084(s32 type, s32 idx, s32 b, const void *c)
{
    Bg4084 s3, s2, s1, s0;
    VramRequest blk;
    u8 *base;
    s32 w;
    s32 h;
    s32 r;

    if (idx != -1) {
        r = (s16)idx;
    } else {
        r = func_arm9_0204B8E4(type, b);
    }
    switch (type) {
    case 0:
        base = sub_02002500();
        s3 = *(Bg4084 *)REG_BG0CNT_ADDR;
        if (s3.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 1:
        base = sub_020024ac();
        s1 = *(Bg4084 *)REG_BG1CNT_ADDR;
        if (s1.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 2:
        base = sub_02002434();
        s2 = *(Bg4084 *)REG_BG2CNT_ADDR;
        if (s2.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 3:
        base = sub_0200238c();
        s0 = *(Bg4084 *)REG_BG3CNT_ADDR;
        if (s0.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 4:
        base = (u8 *)0x6400000;
        w = 0x20;
        h = 0x80;
        break;
    }
    blk.flags = 0;
    blk.src = c;
    blk.dst = r * h + base;
    blk.size = b * w;
    func_arm9_02049F5C(&blk);
    return r;
}

/* 0x0204A1D8 */
s32 func_arm9_0204A1D8(s32 type, s32 idx, s32 b, const void *c)
{
    Bg4084 s3, s2, s1, s0;
    VramRequest blk;
    u8 *base;
    s32 w;
    s32 h;
    s32 r;

    if (idx != -1) {
        r = (s16)idx;
    } else {
        r = func_arm9_0204B90C(type, b);
    }
    switch (type) {
    case 0:
        base = sub_020024e0();
        s3 = *(Bg4084 *)REG_DB_BG0CNT_ADDR;
        if (s3.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 1:
        base = sub_0200248c();
        s1 = *(Bg4084 *)REG_DB_BG1CNT_ADDR;
        if (s1.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 2:
        base = sub_020023ec();
        s2 = *(Bg4084 *)REG_DB_BG2CNT_ADDR;
        if (s2.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 3:
        base = sub_0200233c();
        s0 = *(Bg4084 *)REG_DB_BG3CNT_ADDR;
        if (s0.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 4:
        base = (u8 *)0x6600000;
        w = 0x20;
        h = 0x80;
        break;
    }
    blk.flags = 0;
    blk.src = c;
    blk.dst = r * h + base;
    blk.size = b * w;
    func_arm9_02049F5C(&blk);
    return r;
}

/* 0x0204A32C */
s32 func_arm9_0204A32C(s32 a, s32 b, CharacterData *p)
{
    u32 v;
    switch (p->format) {
    case 3:
        v = p->size >> 5;
        break;
    case 4:
        v = p->size >> 6;
        break;
    }
    return func_arm9_0204A084(a, b, (s16)v, p->data);
}

/* 0x0204A368 */
s32 func_arm9_0204A368(s32 a, s32 b, CharacterData *p)
{
    s16 c;
    u32 v;
    switch (p->format) {
    case 3:
        v = p->size >> 5;
        break;
    case 4:
        v = p->size >> 6;
        break;
    }
    c = (s16)(v << 16 >> 16);
    return func_arm9_0204A1D8(a, b, c, p->data);
}

/* 0x0204A3A4 */
u16 *func_arm9_0204A3A4(ScreenCopy *copy) {
    u16 *p = func_arm9_0204A440(copy);
    if (p != 0) {
        sub_02005ce4(p + 2, (u32)p[0] * p[1]);
    }
    return p;
}

/* 0x0204A3D0 */
u16 *func_arm9_0204A3D0(ScreenCopy *copy) {
    u16 *p = func_arm9_0204A470(copy);
    if (p != 0) {
        sub_02005ce4(p + 2, (u32)p[0] * p[1]);
    }
    return p;
}

/* 0x0204A3FC */
void func_arm9_0204A3FC(s32 a, BgGraphics *p)
{
    char *const *q = sub_0205adf0(a);
    p->paletteFile = sub_02081f64(&p->palette, q[0]);
    p->charFile = sub_02081ebc(&p->chars, q[1]);
    p->screenFile = sub_0208200c(&p->screen, q[2]);
}

/* 0x0204A440 */
u16 *func_arm9_0204A440(ScreenCopy *p)
{
    u8 *a = func_arm9_0204A4A0(p->bg);
    s16 b = func_arm9_0204A528(p->bg);
    return func_arm9_0204A678(p, a, b);
}

/* 0x0204A470 */
u16 *func_arm9_0204A470(ScreenCopy *p)
{
    u8 *a = func_arm9_0204A4E4(p->bg);
    s16 b = func_arm9_0204A5D0(p->bg);
    return func_arm9_0204A678(p, a, b);
}

/* 0x0204A4A0 */
void *func_arm9_0204A4A0(u8 n)
{
    if (n == 0) {
        return sub_020027c0();
    }
    if (n == 1) {
        return sub_0200276c();
    }
    if (n == 2) {
        return sub_020026c0();
    }
    if (n == 3) {
        return sub_020025b4();
    }
}

/* 0x0204A4E4 */
void *func_arm9_0204A4E4(u8 n)
{
    if (n == 0) {
        return sub_020027a0();
    }
    if (n == 1) {
        return sub_0200274c();
    }
    if (n == 2) {
        return sub_02002640();
    }
    if (n == 3) {
        return sub_02002534();
    }
}

/* 0x0204A528 */
s16 func_arm9_0204A528(u8 n) {
    B0204A528 a, b, c, d;
    if (n == 0) {
        a = *(B0204A528 *)REG_BG0CNT_ADDR;
        return a.sz;
    }
    if (n == 1) {
        b = *(B0204A528 *)REG_BG1CNT_ADDR;
        return b.sz;
    }
    if (n == 2) {
        c = *(B0204A528 *)REG_BG2CNT_ADDR;
        return c.sz;
    }
    if (n == 3) {
        d = *(B0204A528 *)REG_BG3CNT_ADDR;
        return d.sz;
    }
}

/* 0x0204A5D0 */
s16 func_arm9_0204A5D0(u8 n) {
    B0204A528 a, b, c, d;
    if (n == 0) {
        a = *(B0204A528 *)REG_DB_BG0CNT_ADDR;
        return a.sz;
    }
    if (n == 1) {
        b = *(B0204A528 *)REG_DB_BG1CNT_ADDR;
        return b.sz;
    }
    if (n == 2) {
        c = *(B0204A528 *)REG_DB_BG2CNT_ADDR;
        return c.sz;
    }
    if (n == 3) {
        d = *(B0204A528 *)REG_DB_BG3CNT_ADDR;
        return d.sz;
    }
}

/* 0x0204A678 */
/* Uploads the visible part of a tile map row by row. Every map starts with two halfwords before the tiles. */
u16 *func_arm9_0204A678(ScreenCopy *o, u8 *p2, s16 t)
{
    VramRequest blk;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 limw;
    s16 limh;
    u16 *map;
    s16 first;
    s16 rest;
    s32 i;

    limw = D_0211E0E8[t].x;
    limh = D_0211E0E8[t].y;
    if (o->x < 0) {
        x = 0;
        w = o->w + o->x;
    } else {
        x = o->x;
        w = o->w;
    }
    if (o->y < 0) {
        y = 0;
        h = o->h + o->y;
    } else {
        y = o->y;
        h = o->h;
    }
    if (x + w > limw) {
        w = limw - x;
    }
    if (y + h > limh) {
        h = limh - y;
    }
    if (x >= limw || y >= limh) {
        return 0;
    }
    if (x + w < 0 || y + h < 0) {
        return 0;
    }
    if (w < 1 || h < 1) {
        return 0;
    }
    map = func_arm9_0204AD28(o->srcX + (x - o->x), o->srcY + (y - o->y), w, h, o);
    if (x < 0x20 && x + w > 0x20) {
        first = 0x20 - x;
        rest = w - first;
    } else {
        first = w;
        rest = 0;
    }
    for (i = 0; i < h; i++) {
        blk.flags = 2;
        blk.src = map + i * w + 2;
        blk.dst = p2 + func_arm9_0204B078(t, x, y + i);
        blk.size = first * 2;
        func_arm9_02049F5C(&blk);
        if (rest != 0) {
            blk.flags = 2;
            blk.src = map + i * w + first + 2;
            blk.dst = p2 + func_arm9_0204B078(t, x + first, y + i);
            blk.size = rest * 2;
            func_arm9_02049F5C(&blk);
        }
    }
    return map;
}

/* 0x0204A8E0 */
void func_arm9_0204A8E0(s32 id, s32 x, s32 y, s32 w, s16 h, u16 fill) {
    Rect16 r;
    u16 *buf;
    s16 v = func_arm9_0204A528(id);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    func_arm9_0204AA28(&r, v);
    if (r.w <= 0) {
        return;
    }
    buf = func_arm9_0204A05C(r.w * r.h * 2);
    sub_02007528(buf, fill, r.w * r.h * 2);
    func_arm9_0204AB0C(id, r.x, r.y, r.w, r.h, buf);
}

/* 0x0204A984 */
void func_arm9_0204A984(s32 id, s32 x, s32 y, s32 w, s16 h, u16 fill) {
    Rect16 r;
    u16 *buf;
    s16 v = func_arm9_0204A5D0(id);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    func_arm9_0204AA28(&r, v);
    if (r.w <= 0) {
        return;
    }
    buf = func_arm9_0204A05C(r.w * r.h * 2);
    sub_02007528(buf, fill, r.w * r.h * 2);
    func_arm9_0204AB60(id, r.x, r.y, r.w, r.h, buf);
}

/* 0x0204AA28 */
void func_arm9_0204AA28(Rect16 *r, s16 idx)
{
    s16 w = D_0211E0E8[idx].x;
    s16 h = D_0211E0E8[idx].y;

    if (r->x < 0) {
        r->w = r->w + r->x;
        r->x = 0;
    }
    if (r->y < 0) {
        r->h = r->h + r->y;
        r->y = 0;
    }
    if (r->x + r->w > w) {
        r->w = w - r->x;
    }
    if (r->y + r->h > h) {
        r->h = h - r->y;
    }
    if (r->x < w && r->y < h && r->w > 0 && r->h > 0 && r->x + r->w >= 1 && r->y + r->h >= 1) {
        return;
    }
    r->y = 0;
    r->x = 0;
    r->h = 0;
    r->w = 0;
}

/* 0x0204AB0C */
void func_arm9_0204AB0C(u8 a, s16 b, s16 c, s16 d, s16 e, u16 *f)
{
    u8 *x = func_arm9_0204A4A0(a);
    s16 y = func_arm9_0204A528(a);
    func_arm9_0204ABB4(b, c, d, e, f, x, y);
}

/* 0x0204AB60 */
void func_arm9_0204AB60(u8 a, s16 b, s16 c, s16 d, s16 e, u16 *f)
{
    u8 *x = func_arm9_0204A4E4(a);
    s16 y = func_arm9_0204A5D0(a);
    func_arm9_0204ABB4(b, c, d, e, f, x, y);
}

/* 0x0204ABB4 */
void func_arm9_0204ABB4(s16 x, s16 y, s16 w, s16 rows, u16 *dst, u8 *off, s16 key)
{
    VramRequest blk;
    s16 first;
    s16 rest;
    s32 i;

    if (x < 0x20 && x + w > 0x20) {
        first = 0x20 - x;
        rest = w - first;
    } else {
        first = w;
        rest = 0;
    }
    for (i = 0; i < rows; i++) {
        blk.flags = 2;
        blk.src = dst + i * w;
        blk.dst = off + func_arm9_0204B078(key, x, y + i);
        blk.size = first * 2;
        func_arm9_02049F5C(&blk);
        if (rest != 0) {
            blk.flags = 2;
            blk.src = dst + i * w + first;
            blk.dst = off + func_arm9_0204B078(key, x + first, y + i);
            blk.size = rest * 2;
            func_arm9_02049F5C(&blk);
        }
    }
    sub_02005ce4(dst, w * rows);
}

/* 0x0204AD28 */
u16 *func_arm9_0204AD28(s16 a, s16 b, s16 c, s16 d, ScreenCopy *q)
{
    u16 *buf = func_arm9_0204A05C(c * d * 2 + 4);
    u16 w = q->firstTile + (q->palette << 12);
    s16 f = 0;

    buf[0] = c;
    buf[1] = d;
    if (q->srcW > 0x20) {
        f = 1;
    }
    if (q->srcH > 0x20) {
        f += 2;
    }
    func_arm9_0204ADD4(a, b, c, d, q->srcW, q->src, buf + 2,
                 f, w);
    return buf;
}

/* 0x0204ADD4 */
void func_arm9_0204ADD4(s16 a, s16 b, s16 c, s16 d, s16 e, void *f, void *g, s16 h, u16 i)
{
    Rect16 q;

    q.x = a;
    q.y = b;
    q.w = c;
    q.h = d;
    func_arm9_0204AE50(q, e, f, 0, 0, c, g, h, i);
}

/* 0x0204AE50 */
void func_arm9_0204AE50(Rect16 r, s16 a, u8 *fb, s16 p5, s16 p6, s16 p7, u16 *dst, s16 p9, u16 col)
{
    s16 n1;
    s16 n2;
    s32 i;
    s32 j;
    s32 k;
    u16 *row;
    u16 *src;

    if (r.x < 0x20 && r.x + r.w > 0x20) {
        n1 = (s16)(0x20 - r.x);
        n2 = (s16)(r.w - n1);
    } else {
        n1 = r.w;
        n2 = 0;
    }
    if (a > 0x20) {
        a = 0x20;
    }
    if (fb == 0) {
        for (i = 0; i < r.h; i++) {
            for (j = 0; j < r.w; j++) {
                (dst + p5 + p7 * (p6 + i))[j] = col;
            }
        }
        return;
    }
    for (i = 0; i < r.h; i++) {
        src = (u16 *)(fb + func_arm9_0204B0D0(p9, r.x, r.y + i, a));
        for (j = 0; j < n1; j++) {
            (dst + p5 + p7 * (p6 + i))[j] = col + src[j];
        }
        if (n2 != 0) {
            src = (u16 *)(fb + func_arm9_0204B0D0(p9, r.x + n1, r.y + i, a));
            for (j = 0; j < n2; j++) {
                (dst + p6 + n1 + p7 * (p6 + i))[j] = col + src[j];
            }
        }
    }
}

/* 0x0204B078 */
s32 func_arm9_0204B078(s16 i, s16 x, s16 y)
{
    s32 r = ((x & 0x1f) + (y & 0x1f) * 0x20) * 2;
    if ((x & 0x3f) > 0x1f) {
        r += D_0211E0F8[i][1];
    }
    if ((y & 0x3f) > 0x1f) {
        r += D_0211E0F8[i][2];
    }
    return r;
}

/* 0x0204B0D0 */
s32 func_arm9_0204B0D0(s16 i, s16 x, s16 y, s32 w)
{
    s32 r = ((x & 0x1f) + (y & 0x1f) * w) * 2;
    if ((x & 0x3f) > 0x1f) {
        r += D_0211E0F8[i][1];
    }
    if ((y & 0x3f) > 0x1f) {
        r += D_0211E0F8[i][2];
    }
    return r;
}

/* 0x0204B12C */
u16 *func_arm9_0204B12C(BgLoad *load) {
    u16 *p = func_arm9_0204B294(load);
    if (p != 0) {
        sub_02005ce4(p + 2, (u32)p[0] * p[1]);
    }
    return p;
}

/* 0x0204B158 */
u16 *func_arm9_0204B158(BgLoad *load) {
    u16 *p = func_arm9_0204B37C(load);
    if (p != 0) {
        sub_02005ce4(p + 2, (u32)p[0] * p[1]);
    }
    return p;
}

/* 0x0204B184 */
u16 func_arm9_0204B184(BgGraphics *o, s8 a, u16 b, s8 c, s16 d, s16 e, s16 f, s16 g, s16 h, s16 i)
{
    BgLoad s;
    s.bg = a;
    s.firstTile = b;
    s.palette = c;
    s.paletteCount = sub_0207e2e4(o->paletteFile, o->palette) >> 5;
    s.x = d;
    s.y = e;
    s.w = f;
    s.h = g;
    s.srcX = h;
    s.srcY = i;
    s.colors = o->palette;
    s.chars = o->chars;
    s.screen = o->screen;
    func_arm9_0204B12C(&s);
    return s.firstTile;
}

/* 0x0204B20C */
u16 func_arm9_0204B20C(BgGraphics *o, s8 a, u16 b, s8 c, s16 d, s16 e, s16 f, s16 g, s16 h, s16 i)
{
    BgLoad s;
    s.bg = a;
    s.firstTile = b;
    s.palette = c;
    s.paletteCount = sub_0207e2e4(o->paletteFile, o->palette) >> 5;
    s.x = d;
    s.y = e;
    s.w = f;
    s.h = g;
    s.srcX = h;
    s.srcY = i;
    s.colors = o->palette;
    s.chars = o->chars;
    s.screen = o->screen;
    func_arm9_0204B158(&s);
    return s.firstTile;
}

/* 0x0204B294 */
u16 *func_arm9_0204B294(BgLoad *p)
{
    ScreenCopy s;
    u16 *r = 0;

    if (p->chars != 0) {
        p->firstTile = func_arm9_0204A32C(p->bg, p->firstTile, p->chars);
    }
    if (p->screen != 0) {
        s.bg = p->bg;
        s.firstTile = p->firstTile;
        s.palette = p->palette;
        s.x = p->x;
        s.y = p->y;
        s.srcX = p->srcX;
        s.srcY = p->srcY;
        s.w = p->w;
        s.h = p->h;
        s.src = p->screen->data;
        s.srcW = (u32)p->screen->width >> 3;
        s.srcH = (u32)p->screen->height >> 3;
        r = func_arm9_0204A440(&s);
    }
    if (p->colors != 0) {
        func_arm9_0204CBA0(s.palette << 4, p->paletteCount << 4, p->colors->data);
    }
    return r;
}

/* 0x0204B37C */
u16 *func_arm9_0204B37C(BgLoad *p)
{
    ScreenCopy s;
    u16 *r = 0;

    if (p->chars != 0) {
        p->firstTile = func_arm9_0204A368(p->bg, p->firstTile, p->chars);
    }
    if (p->screen != 0) {
        s.bg = p->bg;
        s.firstTile = p->firstTile;
        s.palette = p->palette;
        s.x = p->x;
        s.y = p->y;
        s.srcX = p->srcX;
        s.srcY = p->srcY;
        s.w = p->w;
        s.h = p->h;
        s.src = p->screen->data;
        s.srcW = (u32)p->screen->width >> 3;
        s.srcH = (u32)p->screen->height >> 3;
        r = func_arm9_0204A470(&s);
    }
    if (p->colors != 0) {
        func_arm9_0204CBB4(s.palette << 4, p->paletteCount << 4, p->colors->data);
    }
    return r;
}

/* 0x0204B464 */
void func_arm9_0204B464(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        D_0214C358[i].x = 0;
        D_0214C358[i].y = 0;
        D_0214C368[i].x = 0;
        D_0214C368[i].y = 0;
    }
}

#define SC(o) ((s32)(o).x & 0x1ff | (((s32)(o).y << 16) & (0x1ff << 16)))
/* 0x0204B4AC */
void func_arm9_0204B4AC(void)
{
    reg_G2_BG0OFS = SC(D_0214C358[0]);
    reg_G2_BG1OFS = SC(D_0214C358[1]);
    if (sub_0205ae10() == 0) {
        reg_G2_BG2OFS = SC(D_0214C358[2]);
    }
    if (sub_0205ae60() == 0) {
        reg_G2_BG3OFS = SC(D_0214C358[3]);
    }
    reg_G2S_DB_BG0OFS = SC(D_0214C368[0]);
    reg_G2S_DB_BG1OFS = SC(D_0214C368[1]);
    if (sub_0205ae98() == 0) {
        reg_G2S_DB_BG2OFS = SC(D_0214C368[2]);
    }
    if (sub_0205aeec() == 0) {
        reg_G2S_DB_BG3OFS = SC(D_0214C368[3]);
    }
}

/* 0x0204B62C */
void func_arm9_0204B62C(s32 p0, s16 p1, s16 p2)
{
    D_0214C358[p0].x = p1;
    D_0214C358[p0].y = p2;
}

/* 0x0204B64C */
void func_arm9_0204B64C(s32 p0, s16 p1, s16 p2)
{
    D_0214C368[p0].x = p1;
    D_0214C368[p0].y = p2;
}

/* 0x0204B66C */
void func_arm9_0204B66C(s32 param_1, s16 *param_2, s16 *param_3)
{
    *param_2 = D_0214C358[param_1].x;
    *param_3 = D_0214C358[param_1].y;
}

/* 0x0204B694 */
void func_arm9_0204B694(s32 param_1, s16 *param_2, s16 *param_3)
{
    *param_2 = D_0214C368[param_1].x;
    *param_3 = D_0214C368[param_1].y;
}

/* 0x0204B6BC */
/* DWDS initMainVramStacks */
void func_arm9_0204B6BC(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4)
{
    D_0214CF1E[0].a[0] = 0;
    D_0214CF1E[0].a[1] = base0;
    D_0214CF1E[1].a[0] = 0;
    D_0214CF1E[1].a[1] = base1;
    D_0214CF1E[2].a[0] = 0;
    D_0214CF1E[2].a[1] = base2;
    D_0214CF1E[3].a[0] = 0;
    D_0214CF1E[3].a[1] = base3;
    D_0214CF1E[4].a[0] = 0;
    D_0214CF1E[4].a[1] = base4;
    func_arm9_0204B7AC(0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff);
}

/* 0x0204B738 */
/* DWDS initSubVramStacks */
void func_arm9_0204B738(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4)
{
    D_0214CC94[0].a[0] = 0;
    D_0214CC94[0].a[1] = base0;
    D_0214CC94[1].a[0] = 0;
    D_0214CC94[1].a[1] = base1;
    D_0214CC94[2].a[0] = 0;
    D_0214CC94[2].a[1] = base2;
    D_0214CC94[3].a[0] = 0;
    D_0214CC94[3].a[1] = base3;
    D_0214CC94[4].a[0] = 0;
    D_0214CC94[4].a[1] = base4;
    func_arm9_0204B7FC(0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff);
}

/* 0x0204B7AC */
/* DWDS initMainVramTopStacks */
void func_arm9_0204B7AC(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4)
{
    D_0214CA0A[0].a[0] = 0;
    D_0214CA0A[0].a[1] = base0;
    D_0214CA0A[1].a[0] = 0;
    D_0214CA0A[1].a[1] = base1;
    D_0214CA0A[2].a[0] = 0;
    D_0214CA0A[2].a[1] = base2;
    D_0214CA0A[3].a[0] = 0;
    D_0214CA0A[3].a[1] = base3;
    D_0214CA0A[4].a[0] = 0;
    D_0214CA0A[4].a[1] = base4;
}

/* 0x0204B7FC */
/* DWDS initSubVramTopStacks */
void func_arm9_0204B7FC(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4)
{
    D_0214C780[0].a[0] = 0;
    D_0214C780[0].a[1] = base0;
    D_0214C780[1].a[0] = 0;
    D_0214C780[1].a[1] = base1;
    D_0214C780[2].a[0] = 0;
    D_0214C780[2].a[1] = base2;
    D_0214C780[3].a[0] = 0;
    D_0214C780[3].a[1] = base3;
    D_0214C780[4].a[0] = 0;
    D_0214C780[4].a[1] = base4;
}

/* 0x0204B84C */
u8 func_arm9_0204B84C(s32 i, s32 d)
{
    s32 n;
    D_0214CF1E[i].a[0] = D_0214CF1E[i].a[0] + 1;
    n = D_0214CF1E[i].a[0];
    if (n < 0x3f) {
        D_0214CF1E[i].a[n + 1] = d + D_0214CF1E[i].a[n];
    }
    return n;
}

/* 0x0204B898 */
u8 func_arm9_0204B898(s32 i, s32 d)
{
    s32 n;
    D_0214CC94[i].a[0] = D_0214CC94[i].a[0] + 1;
    n = D_0214CC94[i].a[0];
    if (n < 0x3f) {
        D_0214CC94[i].a[n + 1] = d + D_0214CC94[i].a[n];
    }
    return n;
}

/* 0x0204B8E4 */
s16 func_arm9_0204B8E4(u8 i, s32 d)
{
    s32 n;

    n = func_arm9_0204B84C(i, d);
    return D_0214CF1E[i].a[n];
}

/* 0x0204B90C */
s16 func_arm9_0204B90C(u8 i, s32 d)
{
    s32 n;

    n = func_arm9_0204B898(i, d);
    return D_0214CC94[i].a[n];
}

/* 0x0204B934 */
void func_arm9_0204B934(u8 i, u16 key)
{
    VramStack *p;
    s32 n;
    if (D_0214CF1E[i].a[0] == 0) {
        return;
    }
    p = &D_0214CF1E[i];
    n = 1;
    if (D_0214CF1E[i].a[0] < 1) {
        return;
    }
    do {
        if ((u16)(key & 0x3ff) == p->a[n]) {
            p->a[0] = n - 1;
            return;
        }
        n++;
    } while (n <= p->a[0]);
}

/* 0x0204B99C */
void func_arm9_0204B99C(u8 i, u16 key)
{
    VramStack *p;
    s32 n;
    if (D_0214CC94[i].a[0] == 0) {
        return;
    }
    p = &D_0214CC94[i];
    n = 1;
    if (D_0214CC94[i].a[0] < 1) {
        return;
    }
    do {
        if ((u16)(key & 0x3ff) == p->a[n]) {
            p->a[0] = n - 1;
            return;
        }
        n++;
    } while (n <= p->a[0]);
}

/* 0x0204BA04 */
void func_arm9_0204BA04(s32 idx) {
    VramStack *p = &D_0214CF1E[idx];
    s16 v = p->a[0];
    if (v != 0) {
        p->a[0] = v - 1;
    }
}

/* 0x0204BA28 */
s32 func_arm9_0204BA28(u8 i, s32 d)
{
    s32 n;
    D_0214CA0A[i].a[0] = D_0214CA0A[i].a[0] + 1;
    n = D_0214CA0A[i].a[0];
    if (n > 0x40) {
        sub_02006fdc();
    }
    if (n < 0x3f) {
        D_0214CA0A[i].a[n + 1] = D_0214CA0A[i].a[n] - d;
        if (D_0214CA0A[i].a[n + 1] < 0) {
            sub_02006fdc();
        }
    }
    return D_0214CA0A[i].a[n + 1];
}

/* 0x0204BAA0 */
s32 func_arm9_0204BAA0(u8 i, s32 d)
{
    s32 n;
    D_0214C780[i].a[0] = D_0214C780[i].a[0] + 1;
    n = D_0214C780[i].a[0];
    if (n > 0x40) {
        sub_02006fdc();
    }
    if (n < 0x3f) {
        D_0214C780[i].a[n + 1] = D_0214C780[i].a[n] - d;
        if (D_0214C780[i].a[n + 1] < 0) {
            sub_02006fdc();
        }
    }
    return D_0214C780[i].a[n + 1];
}

/* 0x0204BB18 */
void func_arm9_0204BB18(s32 i, u32 key)
{
    VramStack *p;
    s32 n;
    if (D_0214CA0A[i].a[0] == 0) {
        return;
    }
    p = &D_0214CA0A[i];
    n = 0;
    if (D_0214CA0A[i].a[0] <= 0) {
        return;
    }
    do {
        if ((u16)(key & 0x3ff) == p->a[n + 2]) {
            p->a[0] = n;
            return;
        }
        n++;
    } while (n < p->a[0]);
}

/* 0x0204BB80 */
void func_arm9_0204BB80(s32 i, u32 key)
{
    VramStack *p;
    s32 n;
    if (D_0214C780[i].a[0] == 0) {
        return;
    }
    p = &D_0214C780[i];
    n = 0;
    if (D_0214C780[i].a[0] <= 0) {
        return;
    }
    do {
        if ((u16)(key & 0x3ff) == p->a[n + 2]) {
            p->a[0] = n;
            return;
        }
        n++;
    } while (n < p->a[0]);
}

/* 0x0204BBE8 */
void func_arm9_0204BBE8(void)
{
    SoundTask *o = sub_02082320(func_arm9_0204BC9C, 0xf000);

    sub_020c33e4(&o->bgmHandle);
    sub_020c33e4(&o->soundHandle);
    sub_020c33e4(&o->groupHandle);
    D_0214C334 = o->id;
    o->state = 0;
    o->bgm = -1;
    o->nextBgm = -1;
    o->sound = -1;
    o->nextSound = -1;
    o->soundGroup = -1;
    o->pauseFlag = 1;
    o->fadeTimer = 0;
    o->fadeFrames = 0x10;
    o->baseLevel = -1;
    o->bgmLevel = -1;
    o->soundLevel = -1;
    sub_020c5200(0, D_0218EA7C);
    sub_020c51c8(0, D_0218EA7C);
    o->baseLevel = sub_020c4538(D_0218EA7C);
}

/* 0x0204BC9C */
void func_arm9_0204BC9C(void) {
    SoundTask *p = sub_0208245c();
    switch (p->state) {
    case 0:
        func_arm9_0204BE10(p);
        func_arm9_0204BD40(p);
        break;
    case 1:
        if ((p->fadeTimer--) != 0) {
            return;
        }
        p->bgm = -1;
        p->state = 0;
        sub_020c444c(D_0218EA7C, p->bgmLevel - 1);
        break;
    case 2:
        sub_020c33f0(p->pauseFlag);
        if (p->pauseFlag == 1) {
            p->pauseFlag = 0;
        } else {
            p->pauseFlag = 1;
        }
        p->state = 0;
        break;
    }
}

/* 0x0204BD40 */
void func_arm9_0204BD40(SoundTask *p)
{
    s32 v = p->nextBgm;

    switch (v) {
    case -2:
        sub_020c3454(&p->bgmHandle, p->fadeFrames);
        p->fadeTimer = p->fadeFrames;
        p->state = 1;
        p->nextBgm = -1;
        return;
    case -1:
        return;
    }
    if (p->bgm == -1) {
        sub_020c51c8(v + 0x56, D_0218EA7C);
        sub_020c5238(v, D_0218EA7C);
        sub_020c54e4(&p->bgmHandle, v);
        p->bgmLevel = sub_020c4538(D_0218EA7C);
        p->bgm = p->nextBgm;
        p->nextBgm = -1;
    } else {
        sub_020c3454(&p->bgmHandle, p->fadeFrames);
        p->fadeTimer = p->fadeFrames;
        p->state = 1;
    }
}

/* 0x0204BE10 */
void func_arm9_0204BE10(SoundTask *p)
{
    s32 v;

    if (p->nextBgm != -1) {
        return;
    }
    v = p->nextSound;
    switch (v) {
    case -2:
        if (D_0211811C[p->sound] == 0) {
            sub_020c3454(&p->soundHandle, 1);
        } else {
            sub_020c3454(&p->groupHandle, 1);
        }
        p->sound = -1;
        p->nextSound = -1;
        break;
    case -1:
        break;
    default:
        if (D_0211811C[v] == 0) {
            sub_020c544c(&p->soundHandle, 0, v);
        } else {
            func_arm9_0204BFE4(D_0211811C[v]);
            sub_020c544c(&p->groupHandle, 0, p->nextSound);
        }
        p->sound = p->nextSound;
        p->nextSound = -1;
        break;
    }
}

/* 0x0204BECC */
void func_arm9_0204BECC(s32 a)
{
    SoundTask *r;
    r = sub_02082478(D_0214C334);
    if (r->bgm == a) {
        return;
    }
    r->nextBgm = a;
    func_arm9_0204BFC4();
    func_arm9_0204C058();
}

/* 0x0204BF00 */
void func_arm9_0204BF00(void)
{
    SoundTask *r;
    r = sub_02082478(D_0214C334);
    if (r->bgm == -1) {
        return;
    }
    r->nextBgm = -2;
    func_arm9_0204BFC4();
    func_arm9_0204C058();
}

/* 0x0204BF38 */
void func_arm9_0204BF38(void)
{
    SoundTask *r;

    r = sub_02082478(D_0214C334);
    r->state = 2;
    r->pauseFlag = 1;
}

/* 0x0204BF60 */
void func_arm9_0204BF60(void)
{
    SoundTask *r;

    r = sub_02082478(D_0214C334);
    r->state = 2;
    r->pauseFlag = 0;
}

/* 0x0204BF88 */
s32 func_arm9_0204BF88(void)
{
    SoundTask *r = sub_02082478(D_0214C334);
    return r->bgm;
}

/* 0x0204BFA4 */
void func_arm9_0204BFA4(s32 p0)
{
    SoundTask *r = sub_02082478(D_0214C334);
    r->nextSound = p0;
}

/* 0x0204BFC4 */
/* Without a parameter list: 0203EF9C hands over a number that nobody reads (arm9_game_b.h) */
void func_arm9_0204BFC4()
{
    SoundTask *r = sub_02082478(D_0214C334);
    r->nextSound = -2;
}

/* 0x0204BFE4 */
void func_arm9_0204BFE4(s32 a)
{
    SoundTask *o = sub_02082478(D_0214C334);
    if (a == o->soundGroup) {
        return;
    }
    if (o->soundGroup != -1) {
        func_arm9_0204C058();
    }
    sub_020c5200(0, D_0218EA7C);
    sub_020c51c8(a, D_0218EA7C);
    o->soundLevel = sub_020c4538(D_0218EA7C);
    o->soundGroup = a;
}

/* 0x0204C058 */
void func_arm9_0204C058(void)
{
    SoundTask *o = sub_02082478(D_0214C334);
    if (o->soundGroup == -1) return;
    sub_020c444c(D_0218EA7C, o->soundLevel - 1);
    o->soundGroup = -1;
    o->soundLevel = -1;
}

/* 0x0204C0A8 */
void func_arm9_0204C0A8(void)
{
    u8 *p;
    s32 i;
    p = sub_02082320(func_arm9_0204C274, 0xf002);
    func_arm9_0204C114();
    func_arm9_0204C158();
    *(s32 *)(p + 0x1c) = 1;
    *(s16 *)(p + 0x20) = 0;
    for (i = 0; i < 0x10; i++) {
        D_0214C600[i].kind = 0;
        D_0214C480[i].kind = 0;
    }
}

/* 0x0204C114 */
void func_arm9_0204C114(void)
{
    sub_02007528(D_0214D1C0.colors, 0, 0x2400);
    sub_02007528(D_0214D1C0.target, 0, 0x2400);
    sub_02007528(D_0214D1C0.base, 0, 0x2400);
}

/* 0x0204C158 */
void func_arm9_0204C158(void)
{
    sub_02007528(D_02153DE0.colors, 0, 0x2400);
    sub_02007528(D_02153DE0.target, 0, 0x2400);
    sub_02007528(D_02153DE0.base, 0, 0x2400);
}

/* 0x0204C19C */
void func_arm9_0204C19C(void) { D_0214D1C0.dirty = D_0214D1C0.dirty | 4; }

/* 0x0204C1B4 */
void func_arm9_0204C1B4(void) { D_02153DE0.dirty = D_02153DE0.dirty | 4; }

/* 0x0204C1CC */
void func_arm9_0204C1CC(void) { D_0214D1C0.dirty = D_0214D1C0.dirty & ~4; }

/* 0x0204C1E4 */
void func_arm9_0204C1E4(void) { D_02153DE0.dirty = D_02153DE0.dirty & ~4; }

/* 0x0204C1FC */
void func_arm9_0204C1FC(void) { D_0214D1C0.dirty = D_0214D1C0.dirty | 3; }

/* 0x0204C214 */
void func_arm9_0204C214(void) { D_02153DE0.dirty = D_02153DE0.dirty | 3; }

/* 0x0204C22C */
void func_arm9_0204C22C(void) { D_0214D1C0.dirty = D_0214D1C0.dirty & ~3; }

/* 0x0204C244 */
void func_arm9_0204C244(void) { D_02153DE0.dirty = D_02153DE0.dirty & ~3; }

/* 0x0204C25C */
void func_arm9_0204C25C(void) { D_02153DE0.dirty = D_02153DE0.dirty | 1; }

/* 0x0204C274 */
void func_arm9_0204C274(void)
{
    s32 *p = sub_0208245c();
    if (p[7] == 0) {
        return;
    }
    if (p[7] != 1) {
        return;
    }
    func_arm9_0204C2BC(&D_0214D1C0, D_0214C600);
    func_arm9_0204C2BC(&D_02153DE0, D_0214C480);
}

/* 0x0204C2BC */
/* Kinds 2 to 5 and 8 to 11 turn the colors around by stepR places; kinds 8 to 11 count their turns in stepG up to stepB. */
void func_arm9_0204C2BC(PaletteSet *a, PaletteEffect *p)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        if (p->kind != 0) {
        p->wait--;
        if (p->wait < 0) {
        p->wait = p->interval;
        switch (p->kind) {
        case 1:
            if (func_arm9_0204C584(a->colors, p) == 0) {
                p->kind = 0;
            } else {
                func_arm9_0204CC5C(p->start, a);
            }
            break;
        case 12:
            if (func_arm9_0204C584(a->colors, p) != 0) {
                func_arm9_0204CC5C(p->start, a);
            } else {
                func_arm9_0204D760(a, p);
                p->times--;
                if (p->times < 1) {
                    p->kind = 0;
                }
            }
            break;
        case 13:
            if (func_arm9_0204C584(a->colors, p) != 0) {
                func_arm9_0204CC5C(p->start, a);
            } else {
                func_arm9_0204D760(a, p);
            }
            break;
        case 2:
            func_arm9_0204D2A0(a, p);
            p->times--;
            if (p->times < 1) {
                p->kind = 0;
            }
            break;
        case 4:
            func_arm9_0204D36C(a, p);
            p->times--;
            if (p->times < 1) {
                p->kind = 0;
            }
            break;
        case 3:
            func_arm9_0204D2A0(a, p);
            break;
        case 5:
            func_arm9_0204D36C(a, p);
            break;
        case 8:
            func_arm9_0204D2A0(a, p);
            p->stepG++;
            if (p->stepG >= p->stepB) {
                p->kind = 10;
                p->stepG = 0;
                p->times--;
                if (p->times < 1) {
                    p->kind = 0;
                }
            }
            break;
        case 10:
            func_arm9_0204D36C(a, p);
            p->stepG++;
            if (p->stepG >= p->stepB) {
                p->kind = 8;
                p->stepG = 0;
                p->times--;
                if (p->times < 1) {
                    p->kind = 0;
                }
            }
            break;
        case 9:
            func_arm9_0204D2A0(a, p);
            p->stepG++;
            if (p->stepG >= p->stepB) {
                p->kind = 11;
                p->stepG = 0;
            }
            break;
        case 11:
            func_arm9_0204D36C(a, p);
            p->stepG++;
            if (p->stepG >= p->stepB) {
                p->kind = 9;
                p->stepG = 0;
            }
            break;
        }
        }
        }
        p++;
    }
}

/* 0x0204C584 */
s32 func_arm9_0204C584(u16 *pal, PaletteEffect *f)
{
    s32 i;
    s32 n;
    s32 idx;
    n = 0;
    i = 0;
    idx = f->start;

    if (f->count > 0) {
        for (; i < f->count; i++, idx++) {
            s32 t = f->colors[i];
            s32 c = pal[idx];
            if ((c & 0x7fff) != (t & 0x7fff)) {
                s32 cr = c & 0x1f;
                s32 tr = t & 0x1f;
                s32 cg = c & 0x3e0;
                s32 cb = c & 0x7c00;
                s32 tg = t & 0x3e0;
                s32 tb = t & 0x7c00;
                if (cr < tr) {
                    cr = cr + f->stepR;
                    if (cr > tr) cr = tr;
                } else if (cr > tr) {
                    cr = cr - f->stepR;
                    if (cr < tr) cr = tr;
                }
                if (cg < tg) {
                    cg = cg + f->stepG;
                    if (cg > tg) cg = tg;
                } else if (cg > tg) {
                    cg = cg - f->stepG;
                    if (cg < tg) cg = tg;
                }
                if (cb < tb) {
                    cb = cb + f->stepB;
                    if (cb > tb) cb = tb;
                } else if (cb > tb) {
                    cb = cb - f->stepB;
                    if (cb < tb) cb = tb;
                }
                pal[idx] = (u16)(cr | (cb | cg));
                n++;
            }
        }
    }
    return n;
}

/* 0x0204C6AC */
void func_arm9_0204C6AC(void)
{
    if ((D_0214D1C0.dirty & 4) == 0) {
        if ((D_0214D1C0.dirty & 1) != 0) {
            sub_02005ce4(D_0214D1C0.colors, 0x200);
            sub_02003758(D_0214D1C0.colors, 0, 0x200);
            sub_02005ce4(&D_0214D1C0.colors[0x900], 0x200);
            sub_02003688(&D_0214D1C0.colors[0x900], 0, 0x200);
        }
        if ((D_0214D1C0.dirty & 2) != 0) {
            if (sub_020011a8() != 0) {
                sub_02002d18();
                sub_02002c98(&D_0214D1C0.colors[0x100], 0, 0x1000);
                sub_02002c98(&D_0214D1C0.colors[0x100], 0x2000, 0x1000);
                sub_02002c98(&D_0214D1C0.colors[0x100], 0x4000, 0x1000);
                sub_02002c98(&D_0214D1C0.colors[0x100], 0x6000, 0x1000);
                sub_02002c34();
            }
            if (sub_02001198() != 0) {
                sub_02002bc4();
                sub_02002b50(&D_0214D1C0.colors[0xa00], 0, 0x1000);
                sub_02002af8();
            }
        }
        D_0214D1C0.dirty = D_0214D1C0.dirty & ~3;
    }
    if ((D_02153DE0.dirty & 4) != 0) return;
    if ((D_02153DE0.dirty & 1) != 0) {
        sub_02005ce4(D_02153DE0.colors, 0x200);
        sub_020036f0(D_02153DE0.colors, 0, 0x200);
        sub_02005ce4(&D_02153DE0.colors[0x900], 0x200);
        sub_02003620(&D_02153DE0.colors[0x900], 0, 0x200);
    }
    if ((D_02153DE0.dirty & 2) != 0) {
        if (sub_02001188() != 0) {
            sub_02002ad4();
            sub_02002a60(&D_02153DE0.colors[0x100], 0, 0x1000);
            sub_02002a60(&D_02153DE0.colors[0x100], 0x2000, 0x1000);
            sub_02002a60(&D_02153DE0.colors[0x100], 0x4000, 0x1000);
            sub_02002a60(&D_02153DE0.colors[0x100], 0x6000, 0x1000);
            sub_02002a14();
        }
        if (sub_02001178() != 0) {
            sub_020029f0();
            sub_0200297c(&D_02153DE0.colors[0xa00], 0, 0x1000);
            sub_02002930();
        }
    }
    D_02153DE0.dirty = D_02153DE0.dirty & ~3;
}

/* 0x0204C8AC */
void func_arm9_0204C8AC(s32 a, s32 n, s16 add)
{
    u16 *src = func_arm9_0204D85C(a);
    u16 *dst = func_arm9_0204D81C(a);
    s16 i;

    i = 0;
    if (n <= 0) return;
    do {
        u32 c = src[i];
        s16 r = c & 0x1f;
        s16 g = (c & 0x3e0) >> 5;
        s16 b = (c & 0x7c00) >> 10;
        r += add;
        g += add;
        b += add;
        if (r < 0) r = 0;
        if (r > 0x1f) r = 0x1f;
        if (g < 0) g = 0;
        if (g > 0x1f) g = 0x1f;
        if (b < 0) b = 0;
        if (b > 0x1f) b = 0x1f;
        dst[i] = r | ((b << 10) | (g << 5));
        i++;
    } while (i < n);
}

/* 0x0204C98C */
void func_arm9_0204C98C(s32 a, s32 n, s16 add)
{
    u16 *src = func_arm9_0204D86C(a);
    u16 *dst = func_arm9_0204D82C(a);
    s16 i;

    i = 0;
    if (n <= 0) return;
    do {
        u32 c = src[i];
        s16 r = c & 0x1f;
        s16 g = (c & 0x3e0) >> 5;
        s16 b = (c & 0x7c00) >> 10;
        r += add;
        g += add;
        b += add;
        if (r < 0) r = 0;
        if (r > 0x1f) r = 0x1f;
        if (g < 0) g = 0;
        if (g > 0x1f) g = 0x1f;
        if (b < 0) b = 0;
        if (b > 0x1f) b = 0x1f;
        dst[i] = r | ((b << 10) | (g << 5));
        i++;
    } while (i < n);
}

/* 0x0204CA6C */
void func_arm9_0204CA6C(u32 c, s32 n, s16 step, u16 *pal)
{
    s16 i = 0;
    s16 tr = c & 0x1f;
    s16 tg = (c & 0x3e0) >> 5;
    s16 tb = (c & 0x7c00) >> 10;

    if (n > 0) {
        do {
            u32 col = pal[i];
            s16 cr = col & 0x1f;
            s16 cg = (col & 0x3e0) >> 5;
            s16 cb = (col & 0x7c00) >> 10;
            if (cr != tr) {
                if (cr > tr) {
                    cr = cr - step;
                    if (cr < tr) cr = tr;
                } else if (cr < tr) {
                    cr = cr + step;
                    if (cr > tr) cr = tr;
                }
            }
            if (cg != tg) {
                if (cg > tg) {
                    cg = cg - step;
                    if (cg < tg) cg = tg;
                } else if (cg < tg) {
                    cg = cg + step;
                    if (cg > tg) cg = tg;
                }
            }
            if (cb != tb) {
                if (cb > tb) {
                    cb = cb - step;
                    if (cb < tb) cb = tb;
                } else if (cb < tb) {
                    cb = cb + step;
                    if (cb > tb) cb = tb;
                }
            }
            pal[i] = cr | ((cb << 10) | (cg << 5));
            i++;
        } while (i < n);
    }
}

/* 0x0204CBA0 */
void func_arm9_0204CBA0(s32 a, s32 b, const void *c)
{
    func_arm9_0204CBC8(a, b, c, &D_0214D1C0);
}

/* 0x0204CBB4 */
void func_arm9_0204CBB4(s32 a, s32 b, const void *c)
{
    func_arm9_0204CBC8(a, b, c, &D_02153DE0);
}

/* 0x0204CBC8 */
void func_arm9_0204CBC8(s32 a, s32 n, const void *src, PaletteSet *set)
{
    s32 off;
    s32 sz;
    sz = n * 2;
    off = (u16)(a & 0x3fff);
    sub_020075bc(src, set->colors + off, sz);
    sub_020075bc(src, set->base + off, sz);
    if (!(a & 0x4000)) {
        s32 o2 = off & 0xfff0;
        set->colors[o2] = 0;
        set->base[o2] = 0;
    }
    if (a & 0x8000) {
        return;
    }
    func_arm9_0204CC5C(a, set);
}

/* 0x0204CC5C */
void func_arm9_0204CC5C(s16 a, PaletteSet *p)
{
    if ((a >= 0x100 && a < 0x900) || (a >= 0xa00 && a < 0x1200)) {
        p->dirty |= 2;
    } else {
        p->dirty |= 1;
    }
}

/* 0x0204CCA4 */
s32 func_arm9_0204CCA4(s32 a, s32 b, u16 c, s16 d, s16 e)
{
    sub_02007528(func_arm9_0204D81C(a), c, b << 1);
    return func_arm9_0204CE0C(a, b, func_arm9_0204D85C(a), d, e | (e << 5) | (e << 10));
}

/* 0x0204CD00 */
s32 func_arm9_0204CD00(s32 a, s32 b, u16 c, s16 d, s16 e)
{
    sub_02007528(func_arm9_0204D82C(a), c, b << 1);
    return func_arm9_0204CE60(a, b, func_arm9_0204D86C(a), d, e | (e << 5) | (e << 10));
}

/* 0x0204CD5C */
s32 func_arm9_0204CD5C(s32 a, s32 b, u16 c, s16 d, s16 e)
{
    u16 *p = func_arm9_0204D83C(a);
    sub_02007528(p, c, b << 1);
    return func_arm9_0204CE0C(a, b, p, d, (s16)(e | (e << 5) | (e << 10)));
}

/* 0x0204CDB4 */
s32 func_arm9_0204CDB4(s32 a, s32 b, u16 c, s16 d, s16 e)
{
    u16 *p = func_arm9_0204D84C(a);
    sub_02007528(p, c, b << 1);
    return func_arm9_0204CE60(a, b, p, d, (s16)(e | (e << 5) | (e << 10)));
}

/* 0x0204CE0C */
s32 func_arm9_0204CE0C(s32 a, s32 b, u16 *c, s32 d, s16 e)
{
    func_arm9_0204C1CC();
    return func_arm9_0204CEB4(a, b, c, d, e, D_0214C600);
}

/* 0x0204CE60 */
s32 func_arm9_0204CE60(s32 a, s32 b, u16 *c, s32 d, s16 e)
{
    func_arm9_0204C1E4();
    return func_arm9_0204CEB4(a, b, c, d, e, D_0214C480);
}

/* 0x0204CEB4 */
s32 func_arm9_0204CEB4(s16 a, s16 b, u16 *c, s32 d, s16 e, PaletteEffect *base)
{
    s32 i = func_arm9_0204D7B0(base);
    base[i].kind = 1;
    base = base + i;
    base->interval = d;
    base->wait = 0;
    base->times = 0;
    base->start = a;
    base->count = b;
    base->colors = c;
    base->stepR = e & 0x1f;
    base->stepG = e & 0x3e0;
    base->stepB = e & 0x7c00;
    return i;
}

/* 0x0204CF24 */
s32 func_arm9_0204CF24(void)
{
    return func_arm9_0204CF78(-1);
}

/* 0x0204CF34 */
s32 func_arm9_0204CF34(void)
{
    return func_arm9_0204CF8C(-1);
}

/* 0x0204CF44 */
s32 func_arm9_0204CF44(void)
{
    if (func_arm9_0204CF78(-1) != 0 || func_arm9_0204CF8C(-1) != 0) return 1;
    return 0;
}

/* 0x0204CF78 */
s32 func_arm9_0204CF78(s32 a)
{
    return func_arm9_0204CFA0(a, D_0214C600);
}

/* 0x0204CF8C */
s32 func_arm9_0204CF8C(s32 a) {
    return func_arm9_0204CFA0(a, D_0214C480);
}

/* 0x0204CFA0 */
s32 func_arm9_0204CFA0(s32 a, PaletteEffect *b) {
    s32 i;
    if (a == -1) {
        for (i = 0; i < 16; i++) {
            if (b->kind == 1) {
                return 1;
            }
            b++;
        }
        return 0;
    }
    switch (b[a].kind) {
    case 0:
    case 3:
    case 5:
    case 9:
    case 11:
        return 0;
    default:
        return 1;
    }
}

/* 0x0204D030 */
void func_arm9_0204D030(s32 a)
{
    func_arm9_0204D058(a, D_0214C600);
}

/* 0x0204D044 */
void func_arm9_0204D044(s32 a)
{
    func_arm9_0204D058(a, D_0214C480);
}

/* 0x0204D058 */
void func_arm9_0204D058(s32 a, PaletteEffect *b)
{
    if (a == -1) {
        s32 i = 0;
        do {
            b->kind = 0;
            b++;
            i++;
        } while (i < 16);
    } else {
        b[a].kind = 0;
    }
}

/* 0x0204D094 */
void func_arm9_0204D094(s32 a)
{
    func_arm9_0204D0BC(a, D_0214C600);
}

/* 0x0204D0A8 */
void func_arm9_0204D0A8(s32 a)
{
    func_arm9_0204D0BC(a, D_0214C480);
}

/* 0x0204D0BC */
void func_arm9_0204D0BC(s32 a, PaletteEffect *p)
{
    if (a == 0xff) {
        s32 i;
        for (i = 0; i < 16; i++) {
            if (p->kind != 0) {
                p->kind |= 0x80;
            }
            p++;
        }
    } else {
        if (p[a].kind != 0) {
            p[a].kind |= 0x80;
        }
    }
}

/* 0x0204D108 */
void func_arm9_0204D108(s32 i)
{
    func_arm9_0204D130(i, D_0214C600);
}

/* 0x0204D11C */
void func_arm9_0204D11C(s32 i)
{
    func_arm9_0204D130(i, D_0214C480);
}

/* 0x0204D130 */
void func_arm9_0204D130(s32 i, PaletteEffect *base)
{
    if (i == -1) {
        s32 k = 0;
        do {
            if (base->kind != 0) {
                base->kind &= ~0x80;
            }
            k++;
            base++;
        } while (k < 0x10);
    } else {
        PaletteEffect *e = base + i;
        if (e->kind != 0) {
            e->kind &= ~0x80;
        }
    }
}

/* 0x0204D180 */
s32 func_arm9_0204D180(s16 a, s16 b, s16 c, s32 d, s16 e)
{
    return func_arm9_0204D1E0(a, b, c, d, e, D_0214C600);
}

/* 0x0204D1B0 */
s32 func_arm9_0204D1B0(s16 a, s16 b, s16 c, s32 d, s16 e)
{
    return func_arm9_0204D1E0(a, b, c, d, e, D_0214C480);
}

/* 0x0204D1E0 */
s32 func_arm9_0204D1E0(s32 a, s32 b, s8 c, s32 d, s32 e, PaletteEffect *p)
{
    s32 idx = func_arm9_0204D788(p);

    if (e > 0) {
        p[idx].kind = 2;
    } else {
        p[idx].kind = 4;
    }
    if (e == 10000) {
        p[idx].kind = 3;
    } else if (e == -10000) {
        p[idx].kind = 5;
    }
    p[idx].interval = c;
    p[idx].wait = 0;
    p[idx].stepR = d;
    p[idx].stepG = 0;
    p[idx].stepB = 0;
    p[idx].start = a;
    p[idx].count = b;
    if (e < 0) {
        e = -e;
    }
    if (d == 0) {
        d = 1;
    }
    p[idx].times = e * b / d;
    return idx;
}

/* 0x0204D2A0 */
void func_arm9_0204D2A0(PaletteSet *a, PaletteEffect *s)
{
    u16 d[16];
    u16 b[16];
    u16 c[16];
    s32 i;
    u16 *p0 = a->colors + s->start;
    u16 *p1 = a->target + s->start;
    u16 *p2 = a->base + s->start;

    for (i = 0; i < s->count; i++) {
        s32 j = i + s->stepR;
        if (j >= s->count) {
            j -= s->count;
        }
        d[j] = p0[i];
        b[j] = p1[i];
        c[j] = p2[i];
    }
    sub_020075bc(d, p0, s->count * 2);
    sub_020075bc(b, p1, s->count * 2);
    sub_020075bc(c, p2, s->count * 2);
    func_arm9_0204CC5C(s->start, a);
}

/* 0x0204D36C */
void func_arm9_0204D36C(PaletteSet *base, PaletteEffect *c)
{
    u16 ta[16];
    u16 tb[16];
    u16 tc[16];
    u16 *a;
    u16 *b;
    u16 *d;
    s32 i;
    s32 j;

    a = base->colors + c->start;
    b = base->target + c->start;
    d = base->base + c->start;
    for (i = c->count - 1; i >= 0; i--) {
        j = i - c->stepR;
        if (j < 0) {
            j += c->count;
        }
        ta[j] = a[i];
        tb[j] = b[i];
        tc[j] = d[i];
    }
    sub_020075bc(ta, a, c->count * 2);
    sub_020075bc(tb, b, c->count * 2);
    sub_020075bc(tc, d, c->count * 2);
    func_arm9_0204CC5C(c->start, base);
}

/* 0x0204D430 */
void func_arm9_0204D430(s32 a)
{
    func_arm9_0204D458(a, D_0214C600);
}

/* 0x0204D444 */
void func_arm9_0204D444(s32 a)
{
    func_arm9_0204D458(a, D_0214C480);
}

/* 0x0204D458 */
void func_arm9_0204D458(s32 a, PaletteEffect *b)
{
    s32 i;
    if (a == -1) {
        for (i = 0; i < 16; i++) {
            if (b->kind > 1) {
                b->kind = 0;
            }
            b++;
        }
    } else {
        b[a].kind = 0;
    }
}

/* 0x0204D4A0 */
s32 func_arm9_0204D4A0(s16 a, s16 b, s16 c, s32 d, s16 e)
{
    return func_arm9_0204D500(a, b, c, d, e, D_0214C600);
}

/* 0x0204D4D0 */
s32 func_arm9_0204D4D0(s16 a, s16 b, s16 c, s32 d, s16 e)
{
    return func_arm9_0204D500(a, b, c, d, e, D_0214C480);
}

/* 0x0204D500 */
s32 func_arm9_0204D500(s32 a, s32 b, s8 c, s32 d, s16 e, PaletteEffect *t)
{
    s32 idx;
    s32 av;

    idx = func_arm9_0204D788(t);
    if (d < 1) {
        d = 1;
    }
    if (e < 0) {
        av = -e;
    } else {
        av = e;
    }
    if (e > 0) {
        t[idx].kind = 8;
    } else {
        t[idx].kind = 0xa;
    }
    if (e == 0x2710) {
        t[idx].kind = 9;
    } else if (e == -0x2710) {
        t[idx].kind = 0xb;
    }
    t[idx].interval = c;
    t[idx].wait = 0;
    t[idx].stepR = d;
    t[idx].stepG = 0;
    t[idx].stepB = b / d - 1;
    t[idx].start = a;
    t[idx].count = b;
    t[idx].times = av * 2;
    return idx;
}

/* 0x0204D5D0 */
s32 func_arm9_0204D5D0(s32 a, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g)
{
    return func_arm9_0204D670(a, b, c, d, e, f, g, &D_0214D1C0, D_0214C600);
}

/* 0x0204D620 */
s32 func_arm9_0204D620(s32 a, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g)
{
    return func_arm9_0204D670(a, b, c, d, e, f, g, &D_02153DE0, D_0214C480);
}

/* 0x0204D670 */
s32 func_arm9_0204D670(s16 a, s16 b, s32 c, s32 d, s16 e, s16 f, s16 g, PaletteSet *h, PaletteEffect *p)
{
    s32 t;
    u16 *dst;
    u16 *src;
    s32 ff;

    t = func_arm9_0204D788(p);
    dst = h->target + a;
    src = h->base + a;
    ff = f;
    if (ff < 1) ff = 1;
    sub_020075bc(src, dst, b * 2);
    func_arm9_0204CA6C(c, b, d * 31 / 100, dst);
    if (g == 0x2710) {
        p[t].kind = 0xd;
    } else {
        p[t].kind = 0xc;
    }
    p[t].interval = e;
    p[t].wait = 0;
    p[t].start = a;
    p[t].count = b;
    p[t].colors = dst;
    p[t].stepR = ff;
    p[t].stepG = ff << 5;
    p[t].stepB = ff << 10;
    p[t].times = g << 1;
    return t;
}

/* 0x0204D760 */
void func_arm9_0204D760(PaletteSet *param_1, PaletteEffect *param_2)
{
    u16 *target;
    u16 *base;
    s16 idx = param_2->start;

    target = param_1->target + idx;
    base = param_1->base + idx;
    if (param_2->colors == target) {
        param_2->colors = base;
    } else {
        param_2->colors = target;
    }
}

/* 0x0204D788 */
s32 func_arm9_0204D788(PaletteEffect *param_1)
{
    s32 iVar1;

    for (iVar1 = 0; iVar1 < 0x10; iVar1++) {
        if (param_1->kind == 0) {
            break;
        }
        param_1++;
    }
    return iVar1;
}

/* 0x0204D7B0 */
s32 func_arm9_0204D7B0(PaletteEffect *base) {
    s32 i = 0xF;
    PaletteEffect *p = base + 0xF;
    do {
        if (p->kind == 0) {
            return i;
        }
        p--;
        i = i - 1;
    } while (i >= 0);
    return i;
}

/* 0x0204D7D4 */
void func_arm9_0204D7D4(s32 a, s32 b) {
    u16 *c = func_arm9_0204D85C(a);
    func_arm9_0204CBA0(a, b, c);
}

/* 0x0204D7F8 */
void func_arm9_0204D7F8(s32 a, s32 b) {
    u16 *c = func_arm9_0204D86C(a);
    func_arm9_0204CBB4(a, b, c);
}

/* 0x0204D81C */
u16 *func_arm9_0204D81C(s32 i)
{
    return D_0214D1C0.colors + i;
}

/* 0x0204D82C */
u16 *func_arm9_0204D82C(s32 i)
{
    return D_02153DE0.colors + i;
}

/* 0x0204D83C */
u16 *func_arm9_0204D83C(s32 i)
{
    return D_0214D1C0.target + i;
}

/* 0x0204D84C */
u16 *func_arm9_0204D84C(s32 i)
{
    return D_02153DE0.target + i;
}

/* 0x0204D85C */
u16 *func_arm9_0204D85C(s32 i)
{
    return D_0214D1C0.base + i;
}

/* 0x0204D86C */
u16 *func_arm9_0204D86C(s32 i)
{
    return D_02153DE0.base + i;
}
