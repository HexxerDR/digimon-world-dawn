#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u16 *w14;
    s16 h18;
    s16 h1a;
} Cfg;

typedef struct {
    u16 flags;
    void *src;
    void *dest;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 size;
} Blk6;

typedef struct {
    u8 pad0[0xc];
    s32 raw;
} Pal;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen;

typedef struct {
    s32 paletteFile;
    s32 charFile;
    s32 screenFile;
    Pal *palette;
    Chars *chars;
    Screen *screen;
} Gfx;

extern s32 *sub_0205adf0(s32);
extern s32 sub_02081f10(void *, s32);
extern s32 sub_02081e68(void *, s32);
extern s32 sub_02081fb8(void *, s32);
extern void sub_02049f5c(Blk6 *);
extern u32 sub_0207e2e4(s32, Pal *);
extern void sub_0204cba0(u16 a, u16 b, s32 c);
extern void sub_0204a3a4(Cfg *);
extern u8 *(*g_arm9_0211B9B8[])(void);

void func_arm9_0207F478(Gfx *o, s32 k, s32 idx, s32 p3, s16 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a, s16 h2p)
{
    Blk6 a = {0};
    Cfg c = {0};
    s32 *pp;
    Chars *ch;
    Pal *pal;
    Screen *scr;

    pp = sub_0205adf0(k);
    o->paletteFile = sub_02081f10(&o->palette, pp[0]);
    o->charFile = sub_02081e68(&o->chars, pp[1]);
    o->screenFile = sub_02081fb8(&o->screen, pp[2]);
    ch = o->chars;
    a.src = ch->data;
    a.dest = g_arm9_0211B9B8[idx]() + h2p * 0x20;
    a.size = ch->size;
    sub_02049f5c(&a);
    pal = o->palette;
    sub_0204cba0(p3 << 4, sub_0207e2e4(o->paletteFile, pal) >> 1, pal->raw);
    scr = o->screen;
    c.b0 = idx;
    c.h2 = h2p;
    c.h4 = p3;
    c.h6 = p4;
    c.h8 = a8;
    c.ha = aa;
    c.hc = ac;
    c.he = ae;
    c.h10 = a10;
    c.w14 = scr->data;
    c.h18 = a18;
    c.h1a = a1a;
    sub_0204a3a4(&c);
}
