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
} VCopy0205CEC0;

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
} SCopy0205CEC0;

typedef struct {
    u8 pad0[0xc];
    s32 raw;
} Pal0205CEC0;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars0205CEC0;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen0205CEC0;

/* DWDS struct BgGraphics */
typedef struct {
    s32 paletteFile;
    s32 charFile;
    s32 screenFile;
    Pal0205CEC0 *palette;
    Chars0205CEC0 *chars;
    Screen0205CEC0 *screen;
} Gfx0205CEC0;



typedef struct {
    u8 pad0[0x44];
    s32 w44;
    s32 w48;
} Obj0205CEC0;

/* The screen's file-scope variables, laid out as in DWDS stats_screen.c: task id, screen, three backgrounds.
 * The definition order decides their order in .bss. */
static Gfx0205CEC0 sBg1 = {0};          /* 0x02170EF8 */
static Gfx0205CEC0 sBg2 = {0};          /* 0x02170F10 */
static Gfx0205CEC0 sBg0 = {0};          /* 0x02170EE0 */
static Obj0205CEC0 *sScreen = 0;        /* 0x02170EDC */
static s32 sTaskId = 0;                 /* 0x02170ED8 */

s32 sub_02002500(void);
s32 sub_02002434(void);
s32 sub_020024e0(void);
void sub_02049f5c(VCopy0205CEC0 *);
u32 sub_0207e2e4(s32, Pal0205CEC0 *);
void sub_0204cba0(s32, s32, s32);
void sub_0204cbb4(s32, s32, s32);
s32 sub_0204d180(s16, s16, s16, s32, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
u16 *sub_0204a3a4(SCopy0205CEC0 *);
u16 *sub_0204a3d0(SCopy0205CEC0 *);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);


void func_arm9_0205CEC0(Obj0205CEC0 *o)
{
    VCopy0205CEC0 d = {0};
    SCopy0205CEC0 x = {0};
    Chars0205CEC0 *chars;
    Pal0205CEC0 *pal;
    Screen0205CEC0 *scr;
    u32 palSize;

    chars = sBg0.chars;
    d.src = chars->data;
    d.dest = (void *)sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg0.palette;
    palSize = sub_0207e2e4(sBg0.paletteFile, pal) >> 1;
    sub_0204cbb4(0, (u16)palSize, pal->raw);
    o->w44 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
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
    o->w48 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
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

