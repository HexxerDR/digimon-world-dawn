#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    u8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg0204F510;

typedef struct {
    u16 h0;
    s8 b2;
    s8 b3;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
    u16 h1a;
    u16 h1c;
    u8 pad1e[2];
    s32 w20;
    s32 w24;
    u8 b28;
    u8 b29;
    s16 h2a;
    s16 h2c;
    u8 b2e[0x14];
    u8 pad42[2];
    s32 w44;
} Ent0204F510;

typedef struct {
    u16 w0;
    u16 w2;
} Pair0204F510;

typedef struct {
    u8 pad0[6];
    s16 h6;
    u8 pad8[2];
    s16 ha;
    u8 padc[0x1c];
    u16 *p28;
} Rec0204F510;

extern Ent0204F510 g_arm9_02169A98[];
extern s8 g_arm9_021699E8[];
extern Ent0204F510 *sub_0204fbdc(u8);
extern s32 sub_0204b90c(u8, s32);
extern u16 sub_0204baa0(u8, s32);
extern s32 sub_0204b8e4(u8, s32);
extern u16 sub_0204ba28(u8, s32);
extern s32 sub_0204f8fc(s32, u32);
extern void sub_02007444(u16, s32, s32);
extern Rec0204F510 *sub_0204f4fc(u8);
extern void sub_0204add4(s16, s16, s16, s16, s32, u8 *, s32, s32, u16);

u8 func_arm9_0204F510(Cfg0204F510 *c)
{
    u8 i;
    Ent0204F510 *r;
    Rec0204F510 *a;
    s16 v;
    s32 j;

    i = 0;
    do {
        if (g_arm9_02169A98[i].h0 == 0) {
            break;
        }
        i = i + 1;
    } while (i < 8);
    r = sub_0204fbdc(i);
    r->h0 = c->f0;
    r->b28 = i;
    if ((c->f0 & 1) != 0) {
        r->b2 = g_arm9_021699E8[1];
        r->b3 = g_arm9_021699E8[3];
    } else {
        r->b2 = g_arm9_021699E8[2];
        r->b3 = g_arm9_021699E8[0];
    }
    r->h4 = c->f20;
    r->h6 = c->f22;
    r->he = c->f4;
    r->h10 = c->f8;
    r->h12 = c->f18;
    r->h14 = c->f1c;
    r->h16 = 0;
    r->h18 = 0;
    r->h1a = 0;
    r->h1c = 0;
    r->b29 = c->fc;
    r->h2a = c->f10;
    r->h2c = c->f14;
    r->w44 = c->f2c;
    r->h8 = 0xffff;
    r->ha = 0xffff;
    r->hc = 0xffff;
    if ((c->f0 & 1) != 0) {
        if (c->f24 != 0xffff) {
            r->h8 = sub_0204b90c(r->b2, c->f24);
        }
        if (c->f26 != 0xffff) {
            r->ha = sub_0204b90c(r->b3, c->f26);
        }
        if (c->f28 != 0xffff) {
            r->hc = sub_0204baa0(4, c->f28);
        }
    } else {
        if (c->f24 != 0xffff) {
            r->h8 = sub_0204b8e4(r->b2, c->f24);
        }
        if (c->f26 != 0xffff) {
            r->ha = sub_0204b8e4(r->b3, c->f26);
        }
        if (c->f28 != 0xffff) {
            r->hc = sub_0204ba28(4, c->f28);
        }
    }
    if ((c->f0 & 4) != 0) {
        r->w20 = 0;
    } else {
        r->w20 = sub_0204f8fc(c->f18 * c->f1c, c->f0);
        if ((c->f0 & 0x2008) != 0) {
            sub_02007444(r->h6, r->w20, r->h14 * r->h12 * 2);
        } else {
            a = sub_0204f4fc(r->b29);
            v = 0;
            if (a->p28[0] > 0x100) {
                v++;
            }
            if (a->p28[1] > 0x100) {
                v += 2;
            }
            sub_0204add4(r->h2a, r->h2c, r->h12, r->h14, a->p28[0] << 13 >> 16, (u8 *)(a->p28 + 6), r->w20, v, a->h6 | (a->ha << 12));
        }
    }
    if ((c->f0 & 2) != 0) {
        r->w24 = 0;
    } else {
        r->w24 = sub_0204f8fc(c->f18 * c->f1c, c->f0);
        if ((c->f0 & 8) != 0) {
            a = sub_0204f4fc(r->b29);
            v = 0;
            if (a->p28[0] > 0x100) {
                v++;
            }
            if (a->p28[1] > 0x100) {
                v += 2;
            }
            sub_0204add4(r->h2a, r->h2c, r->h12, r->h14, a->p28[0] << 13 >> 16, (u8 *)(a->p28 + 6), r->w24, v, a->h6 | (a->ha << 12));
        } else {
            sub_02007444(r->h4, r->w24, r->h14 * r->h12 * 2);
        }
    }
    j = 0;
    do {
        r->b2e[j] = 0xff;
        j = j + 1;
    } while (j < 0x14);
    r->h0 = r->h0 | 0xc100;
    return i;
}
