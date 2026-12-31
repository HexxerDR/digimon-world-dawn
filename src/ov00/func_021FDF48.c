#include "types.h"
#include "ov00_t.h"

typedef struct {
    u8 pad0[0x1c];
    s16 state;
    s16 timer;
    s16 h20;
    u8 pad22[4];
    u8 b26;
    u8 b27;
    u8 b28;
    u8 b29;
    u8 pad2a[0xa6];
    s32 slot;
} Ctl;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u16 h20;
    u8 pad22[2];
    s32 w24;
} Ent;

extern void *sub_0208245c(void);
extern s32 sub_0202de1c(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_0202eb88(s32);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0204a3fc(s32, void *);
extern s32 sub_0204b184(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0204b20c(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0204d180(s16, s16, s16, s16, s16);
extern s32 sub_0204d1b0(s16, s16, s16, s16, s16);
extern s32 func_ov00_021FAC88(void);
extern s32 func_ov00_021FA95C(s32);
extern void sub_021fcf8c(s32, s32, s32, s32, s32);
extern void sub_021fad10(s32, s32, s32, s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_021fce20(void);
extern s32 sub_021fce58(void);
extern void sub_0202ea98(s32);
extern s32 sub_021fac14(void);
extern void sub_0204bf38(void);
extern void sub_021fcf20(s32);
extern s32 sub_021fe5f8(s32, s32);
extern void sub_0204bfa4(u8);
extern void sub_020338c4(s32);
extern void sub_0203dc1c(s32, s32, s32, s32);
extern void sub_02033918(s32);
extern s32 sub_0205ecc8(u16, s32);
extern s32 sub_0203d528(s16);
extern void sub_0203db84(s32, s32);
extern void sub_0203ec28(u16);
extern void sub_021fabac(void);
extern s32 func_ov00_021FAC98(void);
extern s32 func_ov00_021FACDC(void);
extern void sub_0202ea00(s32);
extern void sub_0204bf60(void);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern void sub_021fde88(void);
extern void sub_021fce8c(void);
extern void sub_021fe660(void);

void func_ov00_021FDF48(void)
{
    Ctl *c;
    Ent *e;
    s32 buf[6];
    s32 a;
    s32 r5;
    s32 h;
    s32 id;

    c = (Ctl *)sub_0208245c();
    if (sub_0202de1c() == -1) {
        return;
    }
    if (c->timer != 0) {
        c->timer--;
        return;
    }
    switch (c->state) {
    case 0:
        sub_0202de40();
        sub_0202de5c();
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202eb88(0xf);
        sub_0204e82c(0, 1);
        sub_0204e848(0, 1);
        sub_0204a3fc(0x75, buf);
        c->b26 = sub_0204b184(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        c->b27 = sub_0204b20c(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        c->b28 = sub_0204d180(10, 6, 6, 1, 10000);
        c->b29 = sub_0204d1b0(10, 6, 6, 1, 10000);
        if (c->h20 == 10) {
            c->state = 500;
        } else {
            c->state = 900;
        }
        break;
    case 500:
        a = func_ov00_021FAC88();
        h = c->h20;
        sub_021fcf8c(1, a, 2, 0, h);
        sub_021fad10(0, 0, 2, 0);
        c->state++;
        break;
    case 501:
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        c->state++;
        break;
    case 502:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        sub_021fce20();
        c->state = 0x258;
        break;
    case 600:
        if (sub_021fce58() != -1) {
            c->state = 0x2710;
        }
        break;
    case 900:
        sub_0202ea98(0xc50);
        a = func_ov00_021FAC88();
        h = c->h20;
        sub_021fcf8c(0, a, 2, 0, h);
        if (sub_021fac14() == 1) {
            sub_021fad10(3, 0, 2, 0);
        } else {
            sub_021fad10(1, c->h20, 2, 0);
        }
        c->state++;
        break;
    case 901:
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        c->state++;
        break;
    case 902:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        if (sub_021fac14() == 1) {
            sub_021fcf20(3);
            sub_0204bf38();
            c->state = 0x44c;
        } else {
            sub_021fce20();
            c->state = 0x3e8;
        }
        break;
    case 1000:
        if (sub_021fce58() == 0x270f) {
            c->state = 0x2710;
        }
        break;
    case 1100:
        c->slot = sub_021fe5f8(0x23ca, 0x25);
        sub_0204bfa4(0xa1);
        c->state++;
        break;
    case 1101:
        a = func_ov00_021FAC88();
        e = (Ent *)func_ov00_021FA95C(a);
        sub_020338c4(e->w24);
        sub_0203dc1c(0, e->w24, 5, 0);
        c->slot = sub_021fe5f8(0x23c7, 0x25);
        sub_0204bfa4(0x8a);
        c->state++;
        break;
    case 1102:
        a = func_ov00_021FAC88();
        e = (Ent *)func_ov00_021FA95C(a);
        sub_02033918(e->w1c);
        sub_0203dc1c(2, e->w1c, 5, 8);
        c->slot = sub_021fe5f8(0x23c9, 0x25);
        sub_0204bfa4(0x8a);
        c->state++;
        break;
    case 1103:
        a = func_ov00_021FAC88();
        e = (Ent *)func_ov00_021FA95C(a);
        r5 = sub_0205ecc8(e->h20, 1);
        h = sub_0203d528((s16)e->h20);
        sub_0203db84(1, h);
        c->slot = sub_021fe5f8(0x23c8, 0x25);
        sub_0204bfa4(0x8a);
        if (r5 != 0) {
            sub_0203ec28(e->h20);
        }
        c->state++;
        break;
    case 1104:
        sub_021fabac();
        r5 = func_ov00_021FAC98();
        if (r5 == func_ov00_021FACDC()) {
            sub_0202ea00(0xd57);
            sub_0204bfa4(0x9f);
            id = 0x23cc;
        } else {
            sub_0204bfa4(0x85);
            id = 0x23cb;
        }
        c->slot = sub_021fe5f8(id, 0x25);
        c->state++;
        break;
    case 1105:
        sub_0204bf60();
        c->state = 0x2710;
        break;
    case 10000:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        c->state++;
        break;
    case 10001:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        sub_021fde88();
        sub_021fce8c();
        sub_021fe660();
        break;
    default:
        break;
    }
}
