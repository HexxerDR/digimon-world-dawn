#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s32 w0;
    s32 w4;
    s16 h8;
    s16 ha;
    s32 wc;
    s32 w10;
    u8 pad14[8];
    s32 w1c;
} Ent020E63E4;

typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[7];
} Row020E63E4;

typedef struct {
    u16 h0;
    u16 pad2[2];
    u16 h6;
} Tab020E63E4;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    Row020E63E4 *w28;
    Ent020E63E4 *w2c;
    s16 h30;
    s16 h32;
    s16 h34;
    u8 pad36[2];
    s32 w38;
    s32 w3c;
} O020E63E4;

typedef struct {
    u8 pad0[0x78];
    s16 h78;
    u16 h7a;
} T020E63E4;

/* The touch position, read the same way in 0x020E676C, which passes it on by value. */
typedef struct {
    u16 x;
    u16 y;
} Touch020E63E4;

extern Tab020E63E4 g_arm9_0212FA28[] __attribute__((aligned(4)));
extern O020E63E4 *sub_0208245c(void);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern s32 sub_020d1108(s32, u16, s16, s16, u16);
extern void sub_020d1254(s32, s32);
extern void sub_020d1274(s32, s32);
extern void sub_020d11c4(s32, s32, s32);
extern T020E63E4 *sub_020d1180(s32, s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_020e676c(O020E63E4 *, s32);
extern void sub_0204bfa4(s32);
extern s32 sub_0208113c(void);
extern u32 sub_02080aac(void);
extern void sub_020d113c(s32, s32);
extern void sub_020e6ab8(O020E63E4 *);

void func_arm9_020E63E4(void)
{
    s32 i;
    O020E63E4 *o;
    Ent020E63E4 *e;
    Touch020E63E4 s;
    T020E63E4 *t;
    s16 y;

    o = sub_0208245c();
    s.x = sub_0208118c();
    s.y = sub_0208119c();
    switch (o->w1c) {
    case 0:
        y = 0xa0;
        for (i = 0; i < 9; i++) {
            e = o->w2c + i;
            e->h8 = (i << 5) + 0x100;
            e->ha = y;
            if (i == 0) {
                e->w10 = 0;
            } else {
                e->w10 = o->w20;
                o->w20 = o->w20 + 1;
                if (o->w20 >= o->w24) {
                    o->w20 = 1;
                }
            }
            e->w4 = sub_020d1108(e->wc, o->w28[e->w10].w0, e->h8, e->ha, i);
            sub_020d1254(e->wc, e->w4);
            sub_020d1274(e->wc, e->w4);
            sub_020d11c4(e->wc, e->w4, 2);
            t = sub_020d1180(e->wc, e->w4);
            t->h7a = o->w28[e->w10].b4;
            t->h78 = 0;
            e->w1c = 0;
            e->w0 = 0;
        }
        o->h32 = o->w2c->h8;
        o->h34 = 0x10;
        sub_0204b62c(0, o->h32 * -1, o->h34 * -1);
        o->w1c = 10;
        return;
    case 10:
        for (i = 0; i < 9; i++) {
            sub_020e676c(o, i);
        }
        o->h32 = o->w2c->h8;
        o->h34 = 0xc;
        if (o->h32 < -0x100) {
            o->h32 = -0x100;
        }
        if ((g_arm9_0212FA28[o->w38].h6 & 1) != 0) {
            if (o->h32 < 0) {
                o->h32 = 0;
                if (o->w3c == 0) {
                    sub_0204bfa4(0x1b);
                    o->w3c = 1;
                }
            }
        }
        sub_0204b62c(0, o->h32 * -1, o->h34 * -1);
        if (o->w2c[8].h8 < -0x20) {
            if ((g_arm9_0212FA28[o->w38].h6 & 2) != 0) {
                o->w1c = 0xf;
            } else {
                o->w1c = 0x14;
            }
        }
        return;
    case 0xf:
        if (sub_0208113c() == 0) {
            if (sub_02080aac() == 0) {
                return;
            }
        }
        o->w1c = 0x14;
        return;
    case 0x14:
        for (i = 0; i < 9; i++) {
            e = o->w2c + i;
            sub_020d113c(e->wc, e->w4);
            e->w4 = -1;
        }
        o->w1c = 0x1e;
        return;
    case 0x1e:
        o->w38 = o->w38 + 1;
        if (g_arm9_0212FA28[o->w38].h0 == 0xffff) {
            o->w1c = 0x28;
            return;
        }
        sub_020e6ab8(o);
        o->w1c = 0;
        return;
    case 0x28:
        break;
    }
}
