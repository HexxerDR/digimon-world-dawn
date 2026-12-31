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
} VCopy022960A8;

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
} SCopy022960A8;

typedef struct {
    u8 pad0[0xc];
    s32 raw;
} Pal022960A8;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars022960A8;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen022960A8;

/* DWDS struct BgGraphics */
typedef struct {
    s32 paletteFile;
    s32 charFile;
    s32 screenFile;
    Pal022960A8 *palette;
    Chars022960A8 *chars;
    Screen022960A8 *screen;
} Gfx022960A8;

typedef struct {
    u8 pad0[0x24];
    Gfx022960A8 *gfx;
    u8 pad1[0x88 - 0x28];
    s32 w88;
    s32 w8c;
} Obj022960A8;

s32 sub_02002500(void);
s32 sub_02002434(void);
s32 sub_020024e0(void);
void sub_02049f5c(VCopy022960A8 *);
u32 sub_0207e2e4(s32, Pal022960A8 *);
void sub_0204cba0(s32, s32, s32);
void sub_0204cbb4(s32, s32, s32);
s32 sub_0204d180(s16, s16, s16, s32, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
u16 *sub_0204a3a4(SCopy022960A8 *);
u16 *sub_0204a3d0(SCopy022960A8 *);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);

void func_ov07_022960A8(Obj022960A8 *o)
{
    VCopy022960A8 d = {0};
    SCopy022960A8 x = {0};
    Chars022960A8 *chars;
    Pal022960A8 *pal;
    Screen022960A8 *scr;
    u32 palSize;

    chars = o->gfx[0].chars;
    d.src = chars->data;
    d.dest = (void *)sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->gfx[0].palette;
    palSize = sub_0207e2e4(o->gfx[0].paletteFile, pal) >> 1;
    sub_0204cbb4(0, (u16)palSize, pal->raw);
    o->w88 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = o->gfx[0].screen;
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

    chars = o->gfx[1].chars;
    d.src = chars->data;
    d.dest = (void *)sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->gfx[1].palette;
    palSize = sub_0207e2e4(o->gfx[1].paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    o->w8c = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = o->gfx[1].screen;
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

    chars = o->gfx[2].chars;
    d.src = chars->data;
    d.dest = (void *)(sub_02002434() + 0x7000);
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->gfx[2].palette;
    palSize = sub_0207e2e4(o->gfx[2].paletteFile, pal) >> 1;
    sub_0204cba0(0x50, (u16)palSize, pal->raw);
    scr = o->gfx[2].screen;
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
