#include "types.h"
#include "arm9_bb.h"

typedef union {
    s32 w;
    s16 h[2];
} Fx020592D4;

typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s16 h8;
    s16 ha;
    u8 padc[2];
    u8 b0e;
    u8 b0f;
    u8 b10;
    u8 b11;
    u8 pad12[6];
    Fx020592D4 f18;
    Fx020592D4 f1c;
    Fx020592D4 f20;
    Fx020592D4 f24;
} Ent020592D4;

typedef struct {
    u8 b0;
    s8 b1;
    u16 h2;
    u8 pad4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 pad8[0x54];
    u8 s5c[0x28];
    u8 s84[0xa4];
    u8 s128[0xa4];
    u16 h1cc;
    u16 h1ce;
    Fx020592D4 f1d0;
    Fx020592D4 f1d4;
    u8 pad1d8[8];
    Fx020592D4 f1e0;
    Fx020592D4 f1e4;
    u8 pad1e8[8];
    Fx020592D4 f1f0;
    Fx020592D4 f1f4;
    Fx020592D4 f1f8;
    Fx020592D4 f1fc;
    Fx020592D4 f200;
    Fx020592D4 f204;
    Fx020592D4 f208;
    Fx020592D4 f20c;
    u8 pad210[8];
    s32 w218;
    s32 w21c;
} Obj020592D4;

extern u8 g_arm9_0216FB74[];
extern Ent020592D4 g_arm9_0216FB80[];
extern Obj020592D4 g_arm9_02170C40[];
extern void sub_0205a650(s8);
extern u8 sub_0205a3f8(s32);
extern void sub_0204c8ac(s32, s32, s32);
extern void sub_0204c1fc(void);
extern void sub_02058f3c(u8, s32, s32);
extern void sub_02059e38(s32);
extern s32 sub_02059778(s32);
extern void sub_0205a434(s32);
extern void sub_02053444(u8 *, s32, s32);
extern void sub_020527d8(u8 *, s32, s32);

void func_arm9_020592D4(void)
{
    s32 i;
    u8 *f;
    Ent020592D4 *e;
    Obj020592D4 *p;
    s32 n;

    i = 0;
    f = g_arm9_0216FB74;
    e = g_arm9_0216FB80;
    do {
        *f = 0;
        if (e->b0e != 0) {
            *f = 1;
            e->f18.w = e->f18.w + e->f1c.w;
            e->h4 = e->f18.h[1];
            e->b0e = e->b0e - 1;
            if (e->b0e == 0) {
                e->h4 = e->h2;
            }
        }
        if (e->b0f != 0) {
            *f = 1;
            e->f20.w = e->f20.w + e->f24.w;
            e->ha = e->f20.h[1];
            e->b0f = e->b0f - 1;
            if (e->b0f == 0) {
                e->ha = e->h8;
            }
        }
        if (e->b10 != e->b11) {
            e->b11 = e->b10;
            sub_0205a650(i);
        }
        i = i + 1;
        f = f + 1;
        e = e + 1;
    } while (i < 0xc);
    n = 7;
    p = g_arm9_02170C40;
    do {
        if ((p->b0 & 0x20) != 0) {
            if (g_arm9_0216FB74[p->b1] == 0) {
                g_arm9_0216FB74[p->b1] = 2;
            }
            if ((p->b0 & 0x10) == 0) {
                p->b0 = p->b0 & ~0x20;
            }
        }
        if ((p->b0 & 1) != 0) {
            if ((p->b0 & 0x40) != 0 && p->h2 != 0) {
                p->h2 = p->h2 - 1;
                if (p->h2 == 0) {
                    sub_0204c8ac((sub_0205a3f8(p->b1) + 5) * 0x10 + 0x900, 0x10, -11);
                    sub_0204c1fc();
                }
            }
            if ((p->b0 & 2) != 0) {
                if (p->h1ce != 0) {
                    p->h1ce = p->h1ce - 1;
                }
                if (p->h1cc != 0 && p->h1ce == 0) {
                    p->f1d0.w = p->f1d0.w + p->w218;
                    p->f1d4.w = p->f1d4.w + p->w21c;
                    sub_02058f3c(p->b5, p->f1d0.h[1], p->f1d4.h[1]);
                    p->f1e0.w = p->f1e0.w + p->w218;
                    p->f1e4.w = p->f1e4.w + p->w21c;
                    p->f1f0.w = p->f1f0.w + p->w218;
                    p->f1f4.w = p->f1f4.w + p->w21c;
                    if (p->b6 != 0xff) {
                        p->f1f8.w = p->f1f8.w + p->w218;
                        p->f1fc.w = p->f1fc.w + p->w21c;
                        sub_02058f3c(p->b6, p->f1f8.h[1], p->f1fc.h[1]);
                    }
                    p->f200.w = p->f200.w + p->w218;
                    p->f204.w = p->f204.w + p->w21c;
                    sub_02058f3c(p->b7, p->f200.h[1], p->f204.h[1]);
                    p->f208.w = p->f208.w + p->w218;
                    p->f20c.w = p->f20c.w + p->w21c;
                    p->h1cc = p->h1cc - 1;
                    if (p->h1cc == 0) {
                        p->b0 = p->b0 & ~2;
                        p->b0 = p->b0 & ~8;
                        if ((p->b0 & 4) != 0) {
                            sub_02059e38(p->b1);
                        }
                    }
                }
            }
            if ((p->b0 & 1) != 0) {
            if ((p->b0 & 0x10) == 0 && sub_02059778(p->b1) == 1) {
                sub_0205a434(p->b1);
            }
            if ((p->b0 & 0x10) == 0) {
                sub_02053444(p->s84, p->f1e0.h[1], p->f1e4.h[1]);
                if (p->b1 <= 5) {
                    sub_02053444(p->s128, p->f1f0.h[1], p->f1f4.h[1]);
                }
                if ((p->b0 & 8) == 0) {
                    sub_020527d8(p->s5c, p->f208.h[1], p->f20c.h[1]);
                }
            } else {
                p->b0 = p->b0 & ~0x10;
            }
            }
        }
        p = p - 1;
        n = n - 1;
    } while (n >= 0);
}
