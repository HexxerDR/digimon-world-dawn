#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x124];
    s32 w124;
    s16 h128;
} In02288AF4;

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad1[0x1c - 0x14];
    u8 *p1c;
    u8 *p20;
    u8 *p24;
    u8 *p28;
    s32 *p2c;
    u8 pad2[0x38 - 0x30];
    s32 w38;
    s32 w3c;
    s32 w40;
    s16 h44;
    u8 pad3[0x4c - 0x46];
    s32 w4c;
    s32 w50;
    u8 b54;
    u8 b55;
    u8 b56;
    u8 b57;
    u8 b58;
    u8 b59;
    u8 pad5a[2];
    s32 w5c;
    s32 w60;
} Task02288AF4;

extern struct {
    s32 w0;
    Task02288AF4 *t;
} g_022A4784;
extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void sub_0202a610(s32);
Task02288AF4 *sub_02082320(void (*)(void), s32);
void func_02289B88(void);
void sub_022900cc(void);
void sub_02081cc4(void);
void sub_02081cdc(void);
void sub_0202eb88(s32);
void sub_02060440(s32);
void sub_02060494(s32);
u8 *sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void func_0201A154(void *, s32, s32);
void func_02289360(void);
void sub_02289364(Task02288AF4 *);
void sub_0228982c(void);

void func_ov07_02288AF4(s32 *o)
{
    Task02288AF4 *t;
    u8 *p;
    u32 v;
    s32 i;
    u32 k;

    sub_0202a610(2);
    sub_02081cc4();
    sub_02081cdc();
    sub_022900cc();
    sub_0202eb88(7);
    sub_02060440(0x180);
    sub_02060494(0x180);
    t = sub_02082320(func_02289B88, 0x11e);
    g_022A4784.t = t;
    t->f10 = func_02289360;
    t->p2c = o;
    t->h44 = 0;
    t->w38 = o[1];
    t->w3c = 0xffff;
    t->w40 = 0xffff;
    t->b59 = 0;
    t->w5c = -1;
    t->w60 = -1;
    p = sub_020c6d68(g_0218EA0C, 0xa60, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->p1c = p;
    func_0201A154(p, 0, 0xa60);
    for (i = 0; i < 5; i++) {
        ((s32 *)(t->p1c + 0x17c))[i] = 0xffff;
    }
    for (i = 0; i < 15; i++) {
        ((s32 *)(t->p1c + 0x190))[i] = 0xffff;
    }
    for (i = 0; i < 5; i++) {
        ((s32 *)(t->p1c + 0x1cc))[i] = 0xffff;
    }
    ((In02288AF4 *)t->p1c)->w124 = -1;
    ((In02288AF4 *)t->p1c)->h128 = 0;
    p = sub_020c6d68(g_0218EA0C, 0x10, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->p20 = p;
    k = 4;
    do {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (--k);
    ((s32 *)t->p20)[1] = -1;
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->p24 = p;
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

    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->p28 = p;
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

    t->w4c = -1;
    t->w50 = -1;
    t->b54 = 0xff;
    t->b55 = 0xff;
    t->b56 = 0xff;
    t->b57 = 0xff;
    t->b58 = 0xff;
    sub_02289364(t);
    sub_0228982c();
}
