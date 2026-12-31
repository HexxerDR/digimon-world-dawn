#include "types.h"
#include "ov07_oc.h"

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
} VCopy022A04C0;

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
} SCopy022A04C0;

typedef struct {
    u8 pad0[0xc];
    s32 raw;
} Pal022A04C0;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars022A04C0;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen022A04C0;

/* DWDS struct BgGraphics */
typedef struct {
    s32 paletteFile;
    s32 charFile;
    s32 screenFile;
    Pal022A04C0 *palette;
    Chars022A04C0 *chars;
    Screen022A04C0 *screen;
} Gfx022A04C0;

typedef struct {
    u8 pad0[0x18];
    s32 w18;
    s32 w1c;
    u8 pad20[0x70 - 0x20];
    Gfx022A04C0 main;
    Gfx022A04C0 frame;
} Work022A04C0;

extern Work022A04C0 g_022A4880;

s32 sub_02002500(void);
s32 sub_02002434(void);
s32 sub_020024e0(void);
void sub_02049f5c(VCopy022A04C0 *);
u32 sub_0207e2e4(s32, Pal022A04C0 *);
void sub_0204cba0(s32, s32, s32);
void sub_0204cbb4(s32, s32, s32);
s32 sub_0204d180(s16, s16, s16, s32, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
u16 *sub_0204a3a4(SCopy022A04C0 *);
u16 *sub_0204a3d0(SCopy022A04C0 *);
void sub_0204b62c(s32, s16, s16);


void func_ov07_022A04C0(void)
{
    VCopy022A04C0 d = {0};
    SCopy022A04C0 x = {0};
    Chars022A04C0 *chars;
    Pal022A04C0 *pal;
    Screen022A04C0 *scr;
    u32 palSize;

    chars = g_022A4880.main.chars;
    d.src = chars->data;
    d.dest = (void *)sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = g_022A4880.main.palette;
    palSize = sub_0207e2e4(g_022A4880.main.paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    g_022A4880.w18 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = g_022A4880.main.screen;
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

    chars = g_022A4880.frame.chars;
    d.src = chars->data;
    d.dest = (void *)(sub_02002434() + 0x7000);
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = g_022A4880.frame.palette;
    palSize = sub_0207e2e4(g_022A4880.frame.paletteFile, pal) >> 1;
    sub_0204cba0(0xd0, (u16)palSize, pal->raw);
    scr = g_022A4880.frame.screen;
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

    chars = g_022A4880.main.chars;
    d.src = chars->data;
    d.dest = (void *)sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = g_022A4880.main.palette;
    palSize = sub_0207e2e4(g_022A4880.main.paletteFile, pal) >> 1;
    sub_0204cbb4(0, (u16)palSize, pal->raw);
    g_022A4880.w1c = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = g_022A4880.main.screen;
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

