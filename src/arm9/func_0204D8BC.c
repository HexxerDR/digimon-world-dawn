#include "types.h"

typedef struct Dw0204D8BCSelf {
    u8 pad0[0x1c];
    s32 state;
    s32 f20;
    s8 f24;
    s8 f25;
    s8 f26;
    u8 f27;
    u16 f28;
    u16 f2a;
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 f30;
    u8 f31;
    u8 f32;
} Dw0204D8BCSelf;

typedef struct Dw0204D8BCCfg {
    u16 a;
    s32 b;
    s32 c;
    s8 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    u16 i;
    u16 j;
    u16 k;
    u16 l;
    u16 m;
    s32 n;
} Dw0204D8BCCfg;

extern void *sub_0208245c(void);
extern u32 sub_02080abc(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_0202eb88(s32);
extern void sub_0202a610(s32);
extern void func_021FC63C(s32, s32);
extern void sub_02067828(void);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0204edbc(s32, s32, s8);
extern s32 sub_0204ef08(s32, s32, s32);
extern s8 sub_0204e8d4(s32, s32, s8);
extern s32 sub_0204e95c(s32, s32, s8);
extern void sub_0204a3fc(s32, void *);
extern u16 sub_0204b184(void *, s8, s32, s8, s8, s8, u8, u8, u8, u8);
extern u16 sub_0204b20c(void *, s8, s32, s8, s8, s8, u8, u8, u8, u8);
extern s32 sub_0204d180(s16, s16, s16, s32, s32);
extern s32 sub_0204d1b0(s16, s16, s16, s32, s32);
extern s32 sub_0204f510(void *);
extern void sub_0204de68(u8, u8, s32);
extern void sub_0204dfe0(u8, u8, u8, s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_0204fbdc(u8);
extern s32 sub_020801a8(s32, s32, s32, s32);
extern void sub_0204bfa4(s32);
extern void sub_0202e110(u16, s32, s32);
extern void sub_0202e1bc(u16, s32, s32);
extern void sub_0204e370(void);

void func_arm9_0204D8BC(void)
{
    Dw0204D8BCSelf *self;
    u8 buf[0x18];
    Dw0204D8BCCfg cfg;
    u32 flags;
    s32 state;

    self = (Dw0204D8BCSelf *)sub_0208245c();
    flags = sub_02080abc();
    state = self->state;

    switch (state) {
    case 0:
        sub_0202de40();
        sub_0202de5c();
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202eb88(11);
        sub_0202a610(2);
        func_021FC63C(0x100, -1);
        sub_02067828();
        sub_0204e82c(1, 2);
        sub_0204e848(1, 2);
        sub_0204edbc(1, -1, 14);
        sub_0204edbc(4, -1, 15);
        sub_0204edbc(5, -1, 15);
        sub_0204edbc(2, -1, 15);
        sub_0204ef08(1, -1, 14);
        sub_0204ef08(4, -1, 15);
        sub_0204ef08(2, -1, 15);
        sub_0204ef08(5, -1, 15);
        self->f24 = sub_0204e8d4(0x62, -1, 0);
        self->f25 = (s8)sub_0204e95c(0x62, -1, 0);
        self->f26 = (s8)sub_0204e95c(0x5e, -1, 3);
        self->state++;
        return;

    case 1:
        sub_0204a3fc(0x59, buf);
        self->f28 = sub_0204b184(buf, 3, 0xffff, 3, 0, 0, 0x20, 0x18, 0, 0);
        self->f2a = sub_0204b20c(buf, 3, 0xffff, 4, 0, 0, 0x20, 0x18, 0, 0);
        self->f31 = sub_0204d180(0x32, 0xe, 6, 1, 0x2710);
        self->f32 = sub_0204d1b0(0x42, 0xe, 6, 1, 0x2710);

        cfg.a = 0;
        cfg.b = 0;
        cfg.c = 8;
        cfg.d = self->f24;
        cfg.e = 0;
        cfg.f = 0;
        cfg.g = 0x10;
        cfg.h = 0x12;
        cfg.i = 0;
        cfg.j = 0;
        cfg.k = cfg.g * cfg.h;
        cfg.l = 0xffff;
        cfg.m = 0xffff;
        cfg.n = 0;
        self->f2c = sub_0204f510(&cfg);

        cfg.a = 0;
        cfg.b = 0;
        cfg.c = 0;
        cfg.d = self->f24;
        cfg.e = 0;
        cfg.f = 0x34;
        cfg.g = 0x20;
        cfg.h = 7;
        cfg.i = 0;
        cfg.j = 0;
        cfg.k = 0x50;
        cfg.l = 0xffff;
        cfg.m = 0xffff;
        cfg.n = 0;
        self->f2d = sub_0204f510(&cfg);

        cfg.a = 1;
        cfg.b = 1;
        cfg.c = 2;
        cfg.d = self->f25;
        cfg.e = 0x2f;
        cfg.f = 0x14;
        cfg.g = 0x11;
        cfg.h = 0x12;
        cfg.i = 0;
        cfg.j = 0;
        cfg.k = cfg.g * cfg.h;
        cfg.l = 0xffff;
        cfg.m = 0xffff;
        cfg.n = 0;
        self->f2e = sub_0204f510(&cfg);

        cfg.a = 1;
        cfg.b = 0;
        cfg.c = 0x14;
        cfg.d = self->f26;
        cfg.e = 0;
        cfg.f = 0x14;
        cfg.g = 0x20;
        cfg.h = 4;
        cfg.i = 0;
        cfg.j = 0;
        cfg.k = 0x18;
        cfg.l = 0xffff;
        cfg.m = 0xffff;
        cfg.n = 0;
        self->f2f = sub_0204f510(&cfg);

        cfg.a = 5;
        cfg.b = 0x13;
        cfg.c = 2;
        cfg.d = self->f25;
        cfg.e = 0;
        cfg.f = 0;
        cfg.g = 0xe;
        cfg.h = 0x11;
        cfg.i = 0;
        cfg.j = 0;
        cfg.k = 0x54;
        cfg.l = 0xffff;
        cfg.m = 0xffff;
        cfg.n = 0;
        self->f30 = sub_0204f510(&cfg);

        self->state++;
        return;

    case 2:
        sub_0204de68(self->f2c, self->f2d, self->f20);
        sub_0204dfe0(self->f2e, self->f2f, self->f30, self->f20);
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        self->state++;
        return;

    case 3:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) == 0) {
            self->state = 500;
        }
        return;

    case 500:
        sub_0204fbdc(self->f2e);
        sub_0204fbdc(self->f2f);
        sub_0204fbdc(self->f30);
        if (!(flags & 2)) {
            if (sub_020801a8(0x10, 0xa8, 0x30, 0x10) == 0) {
                return;
            }
        }
        sub_0204bfa4(3);
        self->state = 10000;
        return;

    case 10000:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        self->state++;
        return;

    case 10001:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        sub_0204e370();
        sub_0202de40();
        sub_0202de5c();
        return;

    default:
        return;
    }
}
