#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u16 h6;
    u8 pad8[2];
    s16 ha;
    s16 hc;
    u16 he;
    u16 h10;
    s16 h12;
} In02071CA4;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8[6];
    u16 h20;
    u8 pad22[0x26];
    s16 h48;
    s16 h4a;
    u16 h4c;
    u16 h4e;
    s16 h50;
    s16 h52;
    u8 b54[0x208];
    s32 w25c[0x83];
    u8 b468[0x108];
    s32 w570;
} Obj02071CA4;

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
} Cfg02071CA4;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Rec02071CA4;

extern Obj02071CA4 g_arm9_0217FE7C[];
extern u16 data_02139EC0[];
extern u8 g_arm9_021251A0[];
extern s32 sub_0203d528(s16);
extern u16 sub_0205f7a4(u8 *, u16 *);
extern Rec02071CA4 *sub_0204fbdc(u8);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern u16 sub_0207a944(u16, s32, s32, u16, u16);
extern void sub_0207c078(s32, s8, s32);
extern void sub_0207c034(s32, s8, s32);
extern s32 sub_0205fb14(Cfg02071CA4 *);

void func_arm9_02071CA4(s16 idx, In02071CA4 *in)
{
    s32 n;
    Obj02071CA4 *p;
    Rec02071CA4 *r;
    Cfg02071CA4 c;
    s32 i;
    s32 off;
    s32 j;

    p = &g_arm9_0217FE7C[idx];
    if ((p->b1 & 1) != 0) {
        return;
    }
    p->b0 = in->b0;
    p->b1 = 3;
    p->h2 = in->h2;
    p->h4 = in->h4;
    p->h20 = in->h6;
    p->h48 = in->ha;
    p->h4a = in->hc;
    p->h4c = in->he;
    p->h4e = in->h10;
    p->h50 = 0x84;
    p->h52 = in->h12;
    i = 0;
    do {
        p->w25c[i] = sub_0203d528(i + 0x121);
        i = i + 1;
    } while (i < 0x83);
    p->h6 = sub_0205f7a4(p->b468, data_02139EC0);
    n = 6;
    if (p->h6 < 6) {
        n = p->h6;
    }
    j = 0;
    if (p->b0 != 0xff) {
        r = sub_0204fbdc(p->b0);
        if ((p->h4e & 1) != 0) {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207aaa8(0x201, (r->he + (p->h2 + 2)) * 8, (r->h10 + (p->h4 + 1 + off)) * 8, p->h20, 0);
                    sub_0207c078(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        } else {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207a944(0x201, (r->he + (p->h2 + 2)) * 8, (r->h10 + (p->h4 + 1 + off)) * 8, p->h20, 0);
                    sub_0207c034(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        }
    } else {
        if ((p->h4e & 1) != 0) {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207aaa8(0x201, (p->h2 + 2) * 8, (p->h4 + 1 + off) * 8, p->h20, 0);
                    sub_0207c078(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        } else {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207aaa8(0x201, (p->h2 + 2) * 8, (p->h4 + 1 + off) * 8, p->h20, 0);
                    sub_0207c034(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        }
    }
    c.p0 = p->w25c;
    c.p4 = (s16 *)p->b468;
    c.b8 = p->h48;
    c.b9 = 0xb;
    c.ha = p->h4a;
    c.hc = p->h4c;
    c.he = -1;
    c.h10 = n;
    c.h12 = 0x39;
    c.p14 = g_arm9_021251A0;
    c.h18 = p->h4e;
    c.h1a = 1;
    c.h1c = p->h52;
    c.p20 = p->b54;
    c.b24 = in->b0;
    for (i = 0; i < 8; i++) {
        c.b25[i] = 0;
    }
    p->w570 = sub_0205fb14(&c);
}
