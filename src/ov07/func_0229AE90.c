#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad1[0x1c - 0x14];
    s16 h1c;
    u8 pad2[0x20 - 0x1e];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad3[0x30 - 0x2c];
    s32 w30;
    u8 b34;
    u8 b35;
    u8 b36;
    u8 b37;
    u8 b38;
    u8 b39;
    u8 b3a;
    u8 b3b;
    u8 b3c;
    u8 pad4[0x48 - 0x3d];
    s32 w48;
    s16 h4c;
    u8 pad5[0x50 - 0x4e];
    s32 w50;
    u8 *p54;
} Task0229AE90;

extern struct {
    s32 w0;
    Task0229AE90 *t;
} g_022A4830;
extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void sub_0229b0c8(void);
void func_ov07_0229B060(void);
void sub_0229bec4(void);
void sub_0229c1c4(Task0229AE90 *);
void sub_0229c56c(void);
Task0229AE90 *sub_02082320(void (*)(void), s32);
u8 *sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0204e82c(s32, s32);
void sub_0204e848(s32, s32);
void sub_020686c8(s32, s32);
void sub_0206871c(s32, s32);
u8 sub_020687d0(s16, s16, s32, s32);
s32 sub_0207aaa8(u16, s32, s32, u16, u16);
s32 sub_0207a944(u16, s32, s32, s32, u16);
void sub_0207c034(s32, s16, s16);

void func_ov07_0229AE90(s32 a)
{
    Task0229AE90 *t;
    u8 *p;
    u32 v;
    func_0202EB88(9);
    func_021FC63C(-1, 0);
    t = sub_02082320(sub_0229b0c8, 0x11d);
    g_022A4830.w0 = func_020824B8((s32)t);
    g_022A4830.t = t;
    t->f10 = func_ov07_0229B060;
    p = sub_020c6d68(g_0218EA0C, 0x1b4, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->p54 = p;
    func_0201A154(p, 0, 0x1b4);
    t->w30 = a;
    t->h1c = 0;
    t->w50 = 0;
    t->b34 = 0xff;
    t->b36 = 0xff;
    t->b35 = 0xff;
    t->b37 = 0xff;
    t->b39 = 0xff;
    t->b38 = 0xff;
    t->b3a = 0xff;
    t->b3b = 0xff;
    t->b3c = 0xff;
    t->w48 = -1;
    t->h4c = 0;
    sub_0229bec4();
    sub_0229c1c4(t);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    sub_0229c56c();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    t->b34 = sub_020687d0(10, 1, 0, 0);
    t->w24 = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    t->w20 = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
    sub_0207c034(t->w20, 1, -1);
    t->w28 = sub_0207a944(0x181, 0xa4, 0xb0, 0xf, 0);
}
