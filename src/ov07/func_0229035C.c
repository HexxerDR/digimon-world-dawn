#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad1[0x1c - 0x14];
    u8 *p1c;
    u8 *p20;
    s32 w24;
    s16 h28;
    s16 h2a;
    u8 b2c;
    u8 b2d;
    u8 b2e;
    u8 b2f;
    u8 b30;
    u8 b31;
    u8 pad2[0x40 - 0x32];
    u8 b40;
} Task0229035C;

extern struct {
    s32 w0;
    s32 w4;
    Task0229035C *t;
} g_022A4784;
extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void sub_022904d8(void);
void sub_02290600(void);
Task0229035C *sub_02082320(void (*)(void), s32);
u8 *sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_022912a8(Task0229035C *);
void sub_022914ec(void);

void func_ov07_0229035C(s32 a, s16 b)
{
    Task0229035C *t;
    u8 *p;
    u32 v;
    func_0202EB88(9);
    func_021FC63C(-1, 0x200);
    t = sub_02082320(sub_02290600, 0x11d);
    g_022A4784.t = t;
    t->f10 = sub_022904d8;
    t->w24 = a;
    t->h28 = b;
    t->h2a = 0;
    p = sub_020c6d68(g_0218EA0C, 0x64, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->p1c = p;
    func_0201A154(p, 0, 0x64);
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->p20 = p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    t->b2c = 0xff;
    t->b2d = 0xff;
    t->b2e = 0xff;
    t->b2f = 0xff;
    t->b30 = 0xff;
    t->b31 = 0xff;
    t->b40 = 0;
    sub_022912a8(t);
    sub_022914ec();
}
