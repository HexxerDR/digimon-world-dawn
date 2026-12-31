#include "types.h"

typedef struct Obj0228D310 {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[4];
    s16 f2c;
    s16 f2e;
    u8 f30;
    u8 f31;
    u8 pad32[2];
    s16 f34;
    s16 f36;
    s16 f38;
    s16 f3a;
    s16 f3c;
    s16 f3e;
    u8 pad40[0x10];
    s32 f50[8];
    s32 f70;
    s32 f74;
    u8 pad78[0x10];
    s32 f88;
} Obj0228D310;

s32 sub_0208113c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
u32 sub_02080aac(void);
u32 sub_02080abc(void);
void sub_0228c790(void *);
u32 sub_02030c20(void);
void sub_020d1234(s32, s32);
void sub_020d1348(s16 *, s32, s32);
s16 sub_020cc924(s32, s32);
s32 sub_020d1294(s32);
void sub_0228d880(void *);

void func_ov06_0228D310(Obj0228D310 *sb)
{
    s32 r4, r5, r6, r7, r8;
    s16 o[4];

    r7 = (s16)(sb->f34 - sb->f3c);
    r8 = (s16)(sb->f36 - sb->f3e);
    r4 = 0;
    r5 = 0;
    if (sb->f30 != 1) {
        goto u_;
    }
    if (sub_0208113c() == 0) {
        goto a_;
    }
    r7 = (s16)sub_0208118c();
    {
        s32 q = sub_0208119c();
        r4 = 1;
        r5 = 1;
        r8 = (s16)q;
    }
    goto t_;

a_:
    if ((sub_02080aac() & 0xf0) == 0) {
        goto f_;
    }
    if ((sub_02080aac() & 0x40) == 0) {
        goto c_;
    }
    r8 = (s16)(r8 - 4);
    if (r8 < 0x30) {
        r5 = 1;
    }
    goto d_;

c_:
    if ((sub_02080aac() & 0x80) == 0) {
        goto d_;
    }
    r8 = (s16)(r8 + 4);
    if (r8 > 0x90) {
        r5 = 1;
    }

d_:
    if ((sub_02080aac() & 0x20) == 0) {
        goto e_;
    }
    r7 = (s16)(r7 - 4);
    if (r7 < 0x40) {
        r4 = 1;
    }
    goto t_;

e_:
    if ((sub_02080aac() & 0x10) == 0) {
        goto t_;
    }
    r7 = (s16)(r7 + 4);
    if (r7 > 0xc0) {
        r4 = 1;
    }
    goto t_;

f_:
    if ((sub_02080abc() & 0x300) == 0) {
        goto t_;
    }
    if (sb->f70 <= 0) {
        goto t_;
    }
    r6 = r4;
    if ((sub_02080abc() & 0x200) != 0) {
        r6 = -1;
        goto g_;
    }
    if ((sub_02080abc() & 0x100) != 0) {
        r6 = 1;
    }

g_:
    if (r6 == 0) {
        goto t_;
    }
    if (sb->f74 == -1) {
        sb->f74 = 0;
        goto l4c4_;
    }
    sub_0228c790(sb);
    if ((sub_02030c20() & 0x10) == 0) {
        sub_020d1234(!(sb->f24 & 1), sb->f50[sb->f74]);
    }
    sb->f74 = (sb->f74 + sb->f70 + r6) % sb->f70;

l4c4_:
    sub_020d1348(o, !(sb->f24 & 1), sb->f50[sb->f74]);
    sb->f38 = (s16)(sb->f3c + (o[0] + o[2] / 2));
    sb->f3a = (s16)(sb->f3e + (o[1] + o[3] / 2));
    sb->f31 = 1;
    return;

t_:
    if (r7 > 0xf8) {
        r7 = 0xf8;
        goto u2_;
    }
    if (r7 < 4) {
        r7 = 4;
    }

u2_:
    if (r8 > 0xbc) {
        r8 = 0xbc;
        goto u_;
    }
    if (r8 < 8) {
        r8 = 8;
    }

u_:
    if (r4 == 0) {
        goto z_;
    }
    if (r7 >= 0x20) {
        goto x_;
    }
    sb->f3c = (s16)(sb->f3c - 4);
    goto y_;

x_:
    if (r7 >= 0x40) {
        goto y_;
    }
    sb->f3c = (s16)(sb->f3c - 2);
    if (sb->f3c > 0) {
        r7 = (s16)(r7 + 2);
    }

y_:
    if (r7 > 0xe0) {
        sb->f3c = (s16)(sb->f3c + 4);
        goto z_;
    }
    if (r7 > 0xc0) {
        sb->f3c = (s16)(sb->f3c + 2);
        if (sb->f3c < sb->f2c) {
            r7 = (s16)(r7 - 2);
        }
    }

z_:
    if (r5 == 0) {
        goto v_;
    }
    if (r8 >= 0x18) {
        goto aa_;
    }
    sb->f3e = (s16)(sb->f3e - 4);
    goto w_;

aa_:
    if (r8 >= 0x30) {
        goto w_;
    }
    sb->f3e = (s16)(sb->f3e - 2);
    if (sb->f3e > 0) {
        r8 = (s16)(r8 + 2);
    }

w_:
    if (r8 > 0xa8) {
        sb->f3e = (s16)(sb->f3e + 4);
        goto v_;
    }
    if (r8 > 0x90) {
        sb->f3e = (s16)(sb->f3e + 2);
        if (sb->f3e < sb->f2e) {
            r8 = (s16)(r8 - 2);
        }
    }

v_:
    if (sb->f3c > sb->f2c) {
        sb->f3c = sb->f2c;
    } else if (sb->f3c < 0) {
        sb->f3c = 0;
    }
    if (sb->f3e > sb->f2e) {
        sb->f3e = sb->f2e;
    } else if (sb->f3e < 0) {
        sb->f3e = 0;
    }
    sb->f38 = (s16)(r7 + sb->f3c);
    sb->f3a = (s16)(r8 + sb->f3e);
    sb->f34 = sub_020cc924(sb->f34, sb->f38);
    sb->f36 = sub_020cc924(sb->f36, sb->f3a);
    if (sb->f30 != 2) {
        return;
    }
    if (sub_020d1294(!(sb->f24 & 1)) != 1) {
        return;
    }
    if (sb->f88 > 0) {
        sb->f88 = sb->f88 - 1;
        return;
    }
    sub_0228d880(sb);
}
