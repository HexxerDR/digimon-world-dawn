#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u16 h6;
} B0203CC88;

typedef struct {
    u8 pad0[0x10];
    u16 h10;
    u8 pad12[2];
    u32 *p14;
    B0203CC88 *p18;
} T0203CC88;

typedef struct {
    u16 h0, h2, h4, h6, h8, ha;
} E0203CC88;

typedef struct {
    u16 attr0, attr1, attr2, attr3;
} Tile0203CC88;

typedef struct {
    u8 pad0[0x26];
    u16 h26;
    u16 h28;
    u16 h2a;
    u16 h2c;
    u16 h2e;
    s16 h30;
    s16 h32;
    s16 h34;
    s16 h36;
    E0203CC88 *p38;
    s16 h3c;
} O0203CC88;

extern T0203CC88 *sub_0204f324(u16);
extern void sub_0204cbb4(s32, u32, void *);
extern O0203CC88 *sub_02082320(char *, s32);
extern u16 *sub_0203c5e8(s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern u16 sub_0204baa0(u8, s32);
extern u16 *sub_02052388(u16, u16);
extern void sub_0204a1d8(s32, s16, s32, u16 *);
extern s32 sub_020824b8(O0203CC88 *);
extern char g_arm9_0203D06C[];
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern Tile0203CC88 g_arm9_02101ECC[];

s32 func_arm9_0203CC88(s32 a, s16 b, s16 c, u16 d, u16 e5, u16 e6, u16 e7, u16 e8)
{
    s32 k;
    T0203CC88 *t;
    u16 *list;
    long area;
    s32 r;
    u32 u;
    s32 i;
    O0203CC88 *o;
    s16 x;
    u16 *glyph;
    u32 *pal;
    u32 palSize;

    t = sub_0204f324(e7);
    pal = t->p14;
    palSize = pal[0];
    area = (s16)((t->p18->h4 / 8u) * (t->p18->h6 / 8u));
    sub_0204cbb4(d * 16 + 0x900, palSize >> 1, pal + 1);
    o = sub_02082320(g_arm9_0203D06C, 0x401);
    o->h32 = b;
    o->h30 = 0;
    o->h36 = c;
    o->h34 = 0;
    o->h28 = e5;
    o->h2a = e6;
    o->h2c = d;
    list = sub_0203c5e8(a);
    o->h2e = 0;
    while (list[o->h2e] != 0xffff) {
        o->h2e++;
    }
    r = sub_020c6d68(g_arm9_0218EA0C[0], o->h2e * 0xc, 4);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10[0]) {
            u = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = u;
    }
    o->p38 = (E0203CC88 *)r;
    o->h26 = sub_0204baa0(4, area * o->h2e);
    for (i = 0; i < o->h2e; i++) {
        o->p38[i].ha = 0xffff;
    }
    x = 0;
    k = 0;
    for (i = 0; list[i] != 0xffff; i++) {
        glyph = sub_02052388(e7, list[i]);
        if (list[i] != 0) {
            E0203CC88 *map = o->p38;

            map[k].h4 = g_arm9_02101ECC[t->h10].attr0;
            map[k].h6 = g_arm9_02101ECC[t->h10].attr1;
            map[k].h8 = g_arm9_02101ECC[t->h10].attr2 | (o->h26 + k) | e6 << 10 | d << 12;
            map[k].ha = g_arm9_02101ECC[t->h10].attr3;
            map[k].h0 = x;
            map[k].h2 = 0;
            sub_0204a1d8(4, o->h26 + k, area, glyph + 1);
            k++;
        }
        if (e8 & 2) {
            x += 8;
        } else {
            x += *glyph;
        }
    }
    o->h3c = x;
    return sub_020824b8(o);
}

