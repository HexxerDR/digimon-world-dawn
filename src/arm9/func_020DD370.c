#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 f0 : 1;
    u16 f1 : 1;
    u16 f2 : 1;
    u16 f3 : 2;
    u16 f5 : 11;
} Flg020DD370;

typedef struct {
    s32 w0;
    Flg020DD370 fl;
    u8 pad6[0x41b];
    u8 b421;
    u8 b422[0x1a];
    u8 b43c[0xdec];
    u8 *p1228;
    s32 w122c;
    s32 w1230;
} Obj020DD370;

extern Obj020DD370 *g_arm9_021FA884;
extern u8 g_arm9_0212F88C[];
extern u8 g_arm9_0212F89C[];
extern void sub_0209d178(void);
extern void sub_0209d8e8(void);
extern s32 sub_0209bbc8(void);
extern void sub_020dbe10(void *);
extern void sub_020dc478(void);
extern void sub_0209bd70(void);
extern s32 sub_0209be04(void);
extern s32 sub_0209b9bc(s32);
extern void sub_02096a8c(u8 *);
extern void sub_0209da5c(u8 *, u8 *, s32, u8 *, u8 *, s32, s32, u8 *, s32);
extern void sub_02007528(void *, s32, s32);
extern void sub_020075bc(u8 *, void *, s32);
extern void sub_0209d54c(void *, s32, void (*)(void), s32);
extern void sub_020de37c(void);
extern void sub_0209d65c(void);
extern void sub_02096d20(u8 *);
extern void sub_020ddf40(u8 *);
extern void sub_020ddfd8(void);
extern s32 sub_020dc81c(void);
extern s32 sub_0209b8cc(s32 *, s32 *);

void func_arm9_020DD370(u8 *p)
{
    Obj020DD370 *o;
    u8 *q;
    u32 n;
    u8 buf[0x34];

    switch (p[2]) {
    case 0xb:
        o = g_arm9_021FA884;
        if (o->fl.f3 != 0) {
            sub_0209d178();
            g_arm9_021FA884->fl.f3 = 0;
        } else if (o->fl.f1 != 0) {
            sub_0209d8e8();
            g_arm9_021FA884->fl.f1 = 0;
        } else if (o->fl.f0 != 0) {
            if (sub_0209bbc8() != 0) {
                g_arm9_021FA884->fl.f0 = 0;
            }
        } else {
            if (o != 0) {
                sub_020dbe10(o);
                g_arm9_021FA884 = 0;
            }
            sub_020dc478();
            p[2] = 0;
        }
        break;
    case 0xd:
        sub_0209bd70();
        if (sub_0209be04() != 0) {
            if (sub_0209b9bc(0) == 0) {
                o = g_arm9_021FA884;
                o->fl.f0 = 1;
                sub_02096a8c(o->p1228);
                q = o->p1228;
                sub_0209da5c(o->b43c, q, 0x2b63, g_arm9_0212F88C, g_arm9_0212F89C, 0, 0, q + 0x40, 0x10);
                sub_02007528(buf, 0, 0x34);
                n = g_arm9_021FA884->b421;
                if (n > 0x19) {
                    n = 0x19;
                }
                sub_020075bc(g_arm9_021FA884->b422, buf, n * 2);
                sub_0209d54c(buf, 0, sub_020de37c, 0);
                p[2] = 0xe;
            }
        }
        break;
    case 0xe:
        sub_0209d65c();
        if (g_arm9_021FA884->fl.f1 != 0) {
            g_arm9_021FA884->fl.f1 = 1;
            sub_02096d20(g_arm9_021FA884->p1228);
            p[2] = 0xf;
        }
        break;
    case 0xf:
        sub_0209d65c();
        break;
    case 0x10:
        sub_0209d65c();
        n = g_arm9_021FA884->fl.f3;
        if (n != 0) {
            if (n == 1) {
                p[2] = 0x11;
            } else if (n == 2) {
                p[2] = 0xf;
            }
        }
        break;
    case 0x11:
        sub_0209d65c();
        sub_020ddf40(p);
        sub_020ddfd8();
        if (sub_020dc81c() > 0) {
            p[2] = 0xa;
        }
        break;
    }
    if (g_arm9_021FA884 != 0) {
        if (sub_0209b8cc(&g_arm9_021FA884->w122c, &g_arm9_021FA884->w1230) != 0) {
            p[2] = 0xa;
        }
    }
}
