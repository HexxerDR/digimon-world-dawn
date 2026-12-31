#include "types.h"

typedef struct {
    s32 f00;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} Obj0228EBEC;

s32 sub_0204a05c(s32);
void sub_0203d86c(s32, s32, s32, s32);
void func_020529AC(void);
s32 sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0207ee30(s32);
void sub_02051330(Obj0228EBEC *);
void sub_02052a0c(Obj0228EBEC *, s32, s32, u16);
void sub_020525b0(void *, s16, s16, u8);
void func_020529C4(void);
void func_02051BC4(void *);

extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void func_ov07_022A40F0(s32 a0, s16 a1, s16 a2, s32 a3, u8 a4)
{
    Obj0228EBEC o;
    u16 *p;
    s32 t1;
    s32 t2;
    u32 m;

    p = (u16 *)sub_0204a05c(10);
    p[0] = 0xd;
    if ((u16)(a0 + 2) <= 1) {
        p[3] = 0;
        p[2] = 0;
        p[1] = 0;
        p[4] = 0xffff;
    } else {
        sub_0203d86c(a0, 3, (s32)(p + 1), 1);
    }
    func_020529AC();
    o.f04 = 2;
    o.f0a = a3 + 1;
    o.f0c = 3;
    o.f12 = 4;
    o.f14 = 2;
    t1 = sub_020c6d68(g_0218EA0C, 0x100, -8);
    if (t1 != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        m = sub_020807f4();
        if (m <= g_0218EA10) {
            m = g_0218EA10;
        }
        g_0218EA10 = m;
    }
    o.f1c = t1;
    t2 = sub_020c6d68(g_0218EA0C, 0x10, -8);
    if (t2 != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        m = sub_020807f4();
        if (m <= g_0218EA10) {
            m = g_0218EA10;
        }
        g_0218EA10 = m;
    }
    o.f20 = t2;
    sub_0207ee30(o.f1c);
    sub_0207ee30(o.f20);
    o.f00 = 0;
    sub_02051330(&o);
    sub_02052a0c(&o, (s32)p, 0, 0x270f);
    sub_020525b0(&o, a1, a2, a4);
    func_020529C4();
    if (o.f12 != 0 && o.f14 != 0) {
        func_02051BC4(&o);
        __clear(&o, sizeof(o));
    }
}
