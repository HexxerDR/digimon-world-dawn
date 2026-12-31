#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    u16 hc;
    s16 he;
    s16 h10;
    u16 h12;
    u16 h14;
} In0206E1FC;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    u8 *p8;
    s32 wc;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
    u16 h1a;
    u8 pad1c[0xa0];
    s32 wbc[4];
    s16 hcc[4];
    s32 wd4;
} Ent0206E1FC;

typedef struct {
    s32 *p0;
    s16 *p4;
    u8 b8;
    u8 b9;
    s16 ha;
    u16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    u8 *p14;
    u16 h18;
    u16 h1a;
    u16 h1c;
    u8 pad1e[2];
    u8 *p20;
    u8 b24;
    u8 b25[8];
} Cfg0206E1FC;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Rec0206E1FC;

extern Ent0206E1FC g_0217EEE8[];
extern u8 g_arm9_02125180[];
extern Rec0206E1FC *sub_0204fbdc(u8);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern u16 sub_0207a944(u16, s32, s32, u16, u16);
extern u8 *func_arm9_02032E70(u16);
extern s32 sub_0203d800(s16);
extern s32 sub_0205fb14(Cfg0206E1FC *);

void func_arm9_0206E1FC(s16 idx, In0206E1FC *in)
{
    Ent0206E1FC *e;
    Rec0206E1FC *r;
    Cfg0206E1FC c;
    s32 i;

    e = &g_0217EEE8[idx];
    if ((e->b1 & 1) != 0) {
        return;
    }
    e->b0 = in->b0;
    e->b1 = 3;
    e->h2 = in->h2;
    e->h4 = in->h4;
    e->p8 = (u8 *)in->w8;
    e->h10 = in->hc;
    e->h12 = in->he;
    e->h14 = in->h10;
    e->h16 = in->h12;
    e->h18 = in->h14;
    e->h1a = 0x48;
    if (e->b0 != 0xff) {
        r = sub_0204fbdc(e->b0);
        if (e->h18 & 1) {
            e->wc = sub_0207aaa8(0x1f6, (r->he + (e->h2 + 9)) * 8, (r->h10 + (e->h4 - 1)) * 8, e->h10, 0);
        } else {
            e->wc = sub_0207a944(0x1f6, (r->he + (e->h2 + 9)) * 8, (r->h10 + (e->h4 - 1)) * 8, e->h10, 0);
        }
    } else {
        if (e->h18 & 1) {
            e->wc = sub_0207aaa8(0x1f6, (e->h2 + 9) * 8, (e->h4 - 1) * 8, e->h10, 0);
        } else {
            e->wc = sub_0207a944(0x1f6, (e->h2 + 9) * 8, (e->h4 - 1) * 8, e->h10, 0);
        }
    }
    i = 0;
    do {
        if (func_arm9_02032E70(((u16 *)e->p8 + i)[0x11]) != 0) {
            e->wbc[i] = sub_0203d800(((s16 *)e->p8 + i)[0x11]);
            e->hcc[i] = i;
        } else {
            e->hcc[i] = -1;
        }
        i = i + 1;
    } while (i < 4);
    c.p0 = e->wbc;
    c.p4 = e->hcc;
    c.b8 = e->h12;
    c.b9 = 9;
    c.ha = e->h14;
    c.hc = e->h16;
    c.he = -1;
    c.h10 = 4;
    c.h12 = 4;
    c.p14 = g_arm9_02125180;
    c.h18 = e->h18;
    c.h1a = 1;
    c.h1c = 0;
    c.p20 = (u8 *)e + 0x1c;
    c.b24 = in->b0;
    i = 0;
    do {
        c.b25[i] = 0;
        i++;
    } while (i < 8);
    e->wd4 = sub_0205fb14(&c);
}
