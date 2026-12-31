#include "types.h"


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
} VCopy0229C1C4;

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
} SCopy0229C1C4;

typedef struct {
    u8 pad0[0xc];
    s32 raw;
} Pal0229C1C4;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars0229C1C4;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen0229C1C4;

/* DWDS struct BgGraphics */
typedef struct {
    s32 paletteFile;
    s32 charFile;
    s32 screenFile;
    Pal0229C1C4 *palette;
    Chars0229C1C4 *chars;
    Screen0229C1C4 *screen;
} Gfx0229C1C4;



typedef struct {
    u8 pad0[0x40];
    s32 w40;
    s32 w44;
} Obj0229C1C4;

/* The screen's file-scope variables, laid out as in DWDS stats_screen.c: task id, screen, three backgrounds.
 * The definition order decides their order in .bss. */
static Gfx0229C1C4 sBg1 = {0};          /* 0x022A4850 */
static Gfx0229C1C4 sBg2 = {0};          /* 0x022A4868 */
static Gfx0229C1C4 sBg0 = {0};          /* 0x022A4838 */
static Obj0229C1C4 *sScreen = 0;        /* 0x022A4834 */
static s32 sTaskId = 0;                 /* 0x022A4830 */

s32 sub_020024e0(void);
s32 sub_02002500(void);
s32 sub_02002434(void);
void sub_02049f5c(VCopy0229C1C4 *);
u32 sub_0207e2e4(s32, Pal0229C1C4 *);
void sub_0204cba0(s32, s32, s32);
void sub_0204cbb4(s32, s32, s32);
s32 sub_0204d180(s16, s16, s16, s32, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
u16 *sub_0204a3a4(SCopy0229C1C4 *);
u16 *sub_0204a3d0(SCopy0229C1C4 *);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);

void func_ov07_0229C1C4(Obj0229C1C4 *o)
{
    VCopy0229C1C4 d = {0};
    SCopy0229C1C4 x = {0};
    Chars0229C1C4 *chars;
    Pal0229C1C4 *pal;
    Screen0229C1C4 *scr;
    u32 palSize;

    chars = sBg0.chars;
    d.src = chars->data;
    d.dest = (void *)sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg0.palette;
    palSize = (u16)sub_0207e2e4(sBg0.paletteFile, pal);
    sub_0204cbb4(0, palSize >> 1, pal->raw);
    o->w40 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = sBg0.screen;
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

    chars = sBg2.chars;
    d.src = chars->data;
    d.dest = (void *)sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg2.palette;
    palSize = sub_0207e2e4(sBg2.paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    o->w44 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = sBg2.screen;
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

    chars = sBg1.chars;
    d.src = chars->data;
    d.dest = (void *)(sub_02002434() + 0x7000);
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg1.palette;
    palSize = sub_0207e2e4(sBg1.paletteFile, pal) >> 1;
    sub_0204cba0(0x50, (u16)palSize, pal->raw);
    scr = sBg1.screen;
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
