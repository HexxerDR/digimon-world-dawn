#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    u16 h14;
    u16 h16;
    u16 h18;
    s16 h1a;
    s16 h1c;
    u16 h1e;
} Src0228F734;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    u16 h14;
    u8 pad16[2];
    s32 w18;
    u16 h1c;
    u16 h1e;
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    u8 pad28[0xf0 - 0x28];
} Ent0228F734;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Pos0228F734;

typedef struct {
    u8 pad0[4];
    struct { u8 pad[0x1c]; u8 *tbl; } *in;
} G0228F734;

extern G0228F734 g_022A4784;

void func_0201A154(void *, s32, s32);
Pos0228F734 *sub_0204fbdc(u8);
s32 sub_0207aaa8(u16, s32, s32, u16, u16);
void sub_0207d298(s32, u16);
void sub_0207c250(s32, s32);
s32 sub_0207a944(u16, s32, s32, u16, u16);
void sub_0207d260(s32, u16);
void sub_0207c21c(s32, s32);

void func_ov07_0228F734(s32 idx, Src0228F734 *s)
{
    Ent0228F734 *e;
    Pos0228F734 *pos;

    if (g_022A4784.in == 0) {
        return;
    }
    e = (Ent0228F734 *)(g_022A4784.in->tbl + 0x6a4) + idx;
    if (e->b1 & 1) {
        return;
    }
    e->b0 = s->b0;
    e->b1 = 3;
    e->h2 = s->h2;
    e->h4 = s->h4;
    e->w8 = s->w8;
    e->hc = s->hc;
    e->he = s->he;
    e->h10 = s->h10;
    e->h12 = s->h12;
    e->h14 = s->h14;
    e->h1c = s->h16;
    e->h1e = s->h18;
    e->h20 = s->h1a;
    e->h22 = s->h1c;
    e->h24 = s->h1e;
    e->h26 = 0x29;
    func_0201A154((u8 *)e + 0x28, 0, 0x28);
    func_0201A154((u8 *)e + 0x50, 0, 0x28);
    func_0201A154((u8 *)e + 0x78, 0, 0x28);
    func_0201A154((u8 *)e + 0xa0, 0, 0x28);
    func_0201A154((u8 *)e + 0xc8, 0, 0x28);
    pos = sub_0204fbdc(e->b0);
    if (e->h24 & 1) {
        e->w18 = sub_0207aaa8(0x1f3, (pos->he + e->h2) * 8, (pos->h10 + e->h4) * 8, e->h1c, 0);
        sub_0207d298(e->w18, e->h1e);
        sub_0207c250(e->w18, 0x10);
    } else {
        e->w18 = sub_0207a944(0x1f3, (pos->he + e->h2) * 8, (pos->h10 + e->h4) * 8, e->h1c, 0);
        sub_0207d260(e->w18, e->h1e);
        sub_0207c21c(e->w18, 0x10);
    }
}
