#include "types.h"
#include "arm9_d.h"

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
} VCopy020789C4;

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
} SCopy020789C4;

typedef struct {
    u8 pad0[0xc];
    s32 raw;
} Pal020789C4;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars020789C4;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen020789C4;

/* DWDS struct BgGraphics */
typedef struct {
    s32 paletteFile;
    s32 charFile;
    s32 screenFile;
    Pal020789C4 *palette;
    Chars020789C4 *chars;
    Screen020789C4 *screen;
} Gfx020789C4;

typedef struct {
    u8 pad0[0x1c];
    Gfx020789C4 *gfx;
    u8 pad20[0x4c - 0x20];
    s32 w4c;
} Obj020789C4;

s32 sub_0200233c(void);
void sub_02049f5c(VCopy020789C4 *);
u32 sub_0207e2e4(s32, Pal020789C4 *);
void sub_0204cbb4(s32, u16, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
void sub_0204a3d0(SCopy020789C4 *);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);

void func_arm9_020789C4(Obj020789C4 *o)
{
    VCopy020789C4 d = {0};
    SCopy020789C4 x = {0};
    Chars020789C4 *chars;
    Pal020789C4 *pal;
    Screen020789C4 *scr;

    chars = o->gfx->chars;
    d.src = chars->data;
    d.dest = (void *)sub_0200233c();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->gfx->palette;
    sub_0204cbb4(0, sub_0207e2e4(o->gfx->paletteFile, pal) >> 1, pal->raw);
    o->w4c = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = o->gfx->screen;
    x.bg = 3;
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
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}
