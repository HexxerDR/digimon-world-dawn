#include "types.h"

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
} Ov07Sub;

typedef struct {
    u8 pad00[0x1c];
    s16 f1c;
    u8 pad1e[0xe];
    Ov07Sub *f2c;
    u8 pad30[0xc];
    s32 f3c;
    u8 pad40[0x2c];
    s32 f6c;
    s32 f70;
    u8 pad74[0x8];
    s16 *f7c;
    u8 pad80[0x18];
    s16 f98;
} Ov07Obj;

extern Ov07Obj *g_022A4780;
extern s16 g_022A436C[];

s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
s32 sub_020778ac(s32);
u32 sub_02080aec(void);
s32 sub_02073428(s16 *, s32);
void sub_0204bfa4(s32);
void sub_020778c4(s32, s32);
void sub_0207c21c(s32, s32);
void sub_0207c284(s32, s32);
void sub_020710d0(s32, s32, s32);
void sub_02070548(s32, u16);
void func_0204C8AC(s32, s16, s16);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);

#define OV07_CASE_BODY()                                  \
    {                                                     \
        if (o->f2c->f08 != a0) {                          \
            o->f2c->f0a = o->f2c->f08;                    \
            r5 = 1;                                       \
            o->f2c->f08 = (s16)a0;                        \
        }                                                 \
    }

void func_ov07_022863D8(s32 a0, s32 a1, s32 a2)
{
    s32 r4;
    s32 r5;
    Ov07Obj *o;

    o = g_022A4780;
    r4 = func_020824B8(a2);
    r5 = 0;
    sub_0208118c();
    sub_0208119c();
    if (o->f3c != -1) {
        o->f2c->f02 = (s16)sub_020778ac(o->f3c);
        switch (o->f2c->f08) {
        case 0:
            if (o->f2c->f02 > 0) {
                if (sub_02080aec() & 0x40) {
                    if (sub_02073428(g_022A436C, o->f2c->f0c) != 1) {
                        o->f2c->f02 = (s16)(o->f2c->f02 - 1);
                        sub_0204bfa4(r5);
                        sub_020778c4(o->f3c, o->f2c->f02);
                        r5 = 1;
                    }
                }
            }
            break;
        case 5:
            if (o->f2c->f02 < o->f2c->f06) {
                if (sub_02080aec() & 0x80) {
                    if (sub_02073428(g_022A436C, o->f2c->f0c) != 1) {
                        o->f2c->f02 = (s16)(o->f2c->f02 + 1);
                        sub_0204bfa4(r5);
                        sub_020778c4(o->f3c, o->f2c->f02);
                        r5 = 1;
                    }
                }
            }
            break;
        default:
            break;
        }
        if (sub_02080aec() & 0x20) {
            if (o->f2c->f02 > 0) {
                o->f2c->f02 = (s16)(o->f2c->f02 - 5);
                if (o->f2c->f02 <= 0) {
                    o->f2c->f02 = 0;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->f3c, o->f2c->f02);
                r5 = 1;
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->f2c->f02 < o->f2c->f06) {
                o->f2c->f02 = (s16)(o->f2c->f02 + 5);
                if (o->f2c->f02 >= o->f2c->f06) {
                    o->f2c->f02 = o->f2c->f06;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->f3c, o->f2c->f02);
                r5 = 1;
            }
        }
        if (o->f2c->f02 <= 0) {
            sub_0207c21c(o->f6c, 0x10);
        } else {
            sub_0207c284(o->f6c, 0x10);
        }
        if (o->f2c->f02 >= o->f2c->f06) {
            sub_0207c21c(o->f70, 0x10);
        } else {
            sub_0207c284(o->f70, 0x10);
        }
    }
    switch (a0) {
    case 0:
        OV07_CASE_BODY();
        break;
    case 1:
        OV07_CASE_BODY();
        break;
    case 2:
        OV07_CASE_BODY();
        break;
    case 3:
        OV07_CASE_BODY();
        break;
    case 4:
        OV07_CASE_BODY();
        break;
    case 5:
        OV07_CASE_BODY();
        break;
    default:
        break;
    }
    if (o->f2c->f04 != o->f2c->f02) {
        sub_020710d0(0, 0, o->f2c->f02);
        o->f2c->f04 = o->f2c->f02;
        r5 = 1;
    }
    if (r5 == 1) {
        sub_02070548(0, (u16)(o->f7c[o->f2c->f02 + o->f2c->f08] + 0x56));
        o->f98 = (s16)(o->f7c[o->f2c->f02 + o->f2c->f08] + 0x56);
        func_0204C8AC(0x31, 6, 0);
        func_0204C8AC(o->f2c->f08 + 0x31, 1, 8);
    }
    if ((func_02080ABC() & 1) == 0) {
        if (sub_0202b828(r4) == 0) {
            return;
        }
    }
    if (o->f2c->f00 <= 0) {
        return;
    }
    sub_0204bfa4(1);
    o->f1c = 0x3fc;
}
