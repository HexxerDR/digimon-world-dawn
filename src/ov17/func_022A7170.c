#include "types.h"

typedef struct Ov17Big {
    u8 pad00[0x1c];
    s32 f1c;
    u16 h20;
    u16 h22;
    s16 h24;
    u8 pad26[6];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    u16 h44;
    u8 pad46[2];
    s32 f48;
    s16 h4c;
    s16 h4e;
    s16 h50;
    u8 pad52[2];
    s32 f54;
    s32 f58;
    u8 pad5c[4];
    s32 f60;
    s32 f64;
    s32 f68;
    s16 h6c;
} Ov17Big;

typedef struct Ov17Q {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
    s16 h12;
    s16 h14;
} Ov17Q;

typedef struct Ov17Obj {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x7c];
    u16 h84;
    u16 h86;
} Ov17Obj;

typedef struct Ov17Blk {
    s32 w[12];
} Ov17Blk;

extern Ov17Blk D_022A7DC0;
extern u8 D_022A7884[];
extern u8 D_022A7798[];

void *sub_0208245c(void);
s32 sub_0202de1c(void);
void sub_0203d43c(void);
void sub_0204ef08(s32, s32, s16);
s32 sub_0204e95c(s32, s32, s16);
s32 sub_0204f510(void *);
void sub_0205014C(u16, s16, s32, s32, s32, s32, s32, s32, s32, s8);
void sub_02050378(s32, s32, s32, s32);
s32 sub_0204d620(s32, s32, s32, s32, s32, s32, s32);
s32 sub_02060a74(u16, s16, s16, u16);
void *sub_02062370(s32);
void sub_0202e2c8(s32, s32, s32);
void sub_0202b404(s32);
void sub_02050304(s32, s32, s32, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204fda8(u8, s32, s32, s32, s32, u16);
void sub_0204ff40(s32);
void sub_0204bfa4(s32);
void *sub_0204fbdc(s32);
s32 sub_0203d440(s16);
s32 sub_022a7970(s32, s16, s32);
s32 sub_0202a7c4(s32, s32, void *);
void sub_0202b93c(s32 x, s32 y, s32 w, s32 h, s32 kind, s32 menu);
void sub_0204c98c(s16, s32, s16);
void sub_0204c214(void);
void sub_022a7ba4(void);

void func_ov17_022A7170(void)
{
    Ov17Big *p;
    Ov17Q *q;
    Ov17Obj *o;
    Ov17Blk blk;
    s32 r7;
    s32 i;

    p = (Ov17Big *)sub_0208245c();
    if (sub_0202de1c() == -1) {
        return;
    }
    if (p->h20 != 0) {
        p->h20--;
        return;
    }
    switch (p->f1c) {
    case 0:
        p->h22 = 0;
        p->f3c = -1;
        p->f58 = 0;
        p->f54 = -1;
        p->f48 = 0;
        sub_0203d43c();
        sub_0204ef08(0, -1, p->h4e);
        p->h24 = sub_0204e95c(0x100, -1, p->h4c);
        blk = D_022A7DC0;
        ((u8 *)blk.w)[0xc] = (u8)p->h24;
        sub_0204f510(&blk);
        sub_0205014C(0x26d, 0x3e7, 0x3e7, p->h50, 0, 0x3f, 1, 0, p->f2c, 0);
        sub_02050378(p->f2c, 0, 0, 0);
        sub_0205014C(0x15a, 0x3e7, 0x3e7, p->h50 + 1, 0, 0x3f, 1, 0, p->f2c, 1);
        sub_0205014C(0x212, 0x3e7, 0x3e7, p->h50 + 2, 0, 0x40, 0, 0, p->f2c, 2);
        p->f60 = sub_0204d620(p->h50 * 16 + 0x900, 0x10, 0x7fff, 0x50, 1, 1, 0x2710);
        p->f64 = sub_02060a74(2, 0x3e7, 0x3e7, 0);
        p->f68 = sub_02060a74(3, 0x3e7, 0x3e7, 1);
        o = sub_02062370(p->f64);
        o->h84 = 1;
        o->h86 = 0x40;
        o = sub_02062370(p->f68);
        o->h84 = 1;
        o->h86 = 0x40;
        sub_0202e2c8(2, 0x32, 0x14);
        p->f1c = 0x1f4;
        return;

    case 0x1f4:
        if (p->f3c == -1 && p->f48 == 0) {
            return;
        }
        p->f54 = -1;
        p->h22 = 0;
        if (p->f58 != 0) {
            sub_0202b404(p->f58);
            p->f58 = 0;
        }
        for (i = 0; i < 3; i++) {
            sub_02050304(p->f2c, i, 0x3e7, 0x3e7);
        }
        o = sub_02062370(p->f64);
        o->h2 = 0x3e7;
        o->h6 = 0x3e7;
        o = sub_02062370(p->f68);
        o->h2 = 0x3e7;
        o->h6 = 0x3e7;
        sub_0204fe74((u8)p->f2c, -1, -1, -1, -1, 0xffff);
        sub_0204fda8((u8)p->f2c, -1, -1, -1, -1, 0xffff);
        sub_0204ff40(p->f2c);
        p->h20 = 10;
        p->f1c = p->f1c + 1;
        return;

    case 0x1f5:
        sub_0204bfa4(p->h6c);
        q = (Ov17Q *)sub_0204fbdc(p->f2c);
        if (p->f48 != 0) {
            p->h22 = p->h22 | 2;
            r7 = sub_022a7970(p->f2c, p->h24, p->f48);
            sub_02050304(p->f2c, 1, 0x78, 0xb8);
        } else {
            r7 = sub_022a7970(p->f2c, p->h24, sub_0203d440(p->f3c));
        }
        p->f38 = r7;
        if (p->h44 & 4) {
            sub_02050304(p->f2c, 2, 0x10, 0x58);
        }
        if (p->h44 & 1) {
            p->f34 = p->f40;
            if (p->f34 < 0 || p->f34 >= r7) {
                p->f34 = 0;
            }
            p->f58 = sub_0202a7c4(0, p->f34, D_022A7884);
            for (i = 0; i < r7; i++) {
                sub_0202b93c(q->h0e * 8 + 0x20, (q->h10 + q->h14 - 1) * 8 - ((r7 - i) << 4),
                             0xc0, 0x10, 0, p->f58);
            }
            p->f1c = 0x258;
        } else if (p->h44 & 8) {
            p->f34 = 0;
            sub_0204c98c(0xa00, 0x10, 0);
            sub_0204c98c(0xa10, 0x10, -15);
            sub_0204c214();
            p->f58 = sub_0202a7c4(0, 0, D_022A7798);
            sub_0202b93c(0x3c, 0x98, 0x28, 0x20, 0, p->f58);
            sub_0202b93c(0x8c, 0x98, 0x28, 0x20, 0, p->f58);
            o = sub_02062370(p->f64);
            o->h2 = 0x48;
            o->h6 = 0xb4;
            o = sub_02062370(p->f68);
            o->h2 = 0x92;
            o->h6 = 0xb4;
            p->f1c = 0x258;
        } else {
            p->f1c = 0x1f4;
        }
        p->f48 = 0;
        p->f3c = -1;
        p->f40 = -1;
        p->h44 = 0;
        return;

    case 0x258:
        if (p->f54 == -1) {
            return;
        }
        if (p->f58 != 0) {
            sub_0202b404(p->f58);
            p->f58 = 0;
        }
        p->f1c = 0x1f4;
        return;

    case 0x2710:
        sub_022a7ba4();
        return;

    default:
        return;
    }
}
