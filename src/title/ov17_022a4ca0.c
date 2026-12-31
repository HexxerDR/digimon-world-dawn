/* Overlay 17, one source file, made from src\ov17\func_<ADDR>.c: 26 functions 0x022A4CA0-0x022A7C24.
 * .rodata 0x022A7C24-0x022A7CEC, .data 0x022A7D00-0x022A7E00, .bss 0x022A7E00-0x022A7E20. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_game.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/arm9_args.h"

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
    u16 *f48;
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
typedef struct Ov17Mid {
    u8 pad00[0x1c];
    s32 f1c;
    u16 h20;
    u8 pad22[2];
    s16 h24;
    u8 pad26[2];
    s32 f28;
    u8 pad2c[8];
    s32 f34;
    s16 h38;
    u8 pad3a[2];
    s32 f3c;
    s16 h40;
    u8 pad42[2];
    s32 f44;
    s32 f48;
    u8 pad4c[4];
    void *f50;
    void *f54;
    void *f58;
    s32 f5c;
    s32 f60;
    s16 *f64;
} Ov17Mid;
/* One row of the tables at 022A7C2C and 022A7C8C (4 rows of 3). */
typedef struct { s16 v[4]; } E8;
typedef struct {
    u32 w[12];
} Blk64;
typedef struct Ov17Ctl {
    u8 pad00[0x1c];
    s32 f1c;
    u16 h20;
    s16 h22;
    s32 f24;
    s32 f28;
    s32 arr2c[3];
    s16 h38;
    u8 pad3a[4];
    s16 h3e;
    s16 h40;
    s16 h42;
    s16 h44;
    s16 h46;
    s32 c48;
} Ov17Ctl;
typedef struct Ov17Blob {
    s16 h0;
    s16 h2;
    s32 w4;
    s32 w8;
    u8 b0c;
    u8 rest[0x30 - 0x0d];
} Ov17Blob;
typedef struct Ov17R {
    u8 pad0[0xe];
    s16 x0e;
    s16 x10;
    s16 x12;
    s16 x14;
} Ov17R;
typedef struct {
    u8 pad0[0x1c];
    s16 state;
    s16 timer;
    u8 pad20[8];
    s8 f28;
    s8 f29;
    s8 f2a;
    u8 pad2b[5];
    s32 res;
    u8 pad34[0xe];
    s16 f42;
    s16 f44;
    u8 pad46[2];
    u16 *f48;
    s16 f4c;
} MenuState;
typedef struct {
    u8 pad0[0x34];
    s32 w34;
    u8 pad38[0x54 - 0x38];
    s32 w54;
    u8 pad58[0x64 - 0x58];
    s32 ids[2];
} R022A7798;
typedef struct {
    u8 pad0[0x24];
    s16 h24;
    u8 pad26[6];
    s32 w2C;
    u8 pad30[0x28];
    s32 w58;
    u8 pad5C[4];
    s32 w60;
    s32 w64;
    s32 w68;
} Obj7BA4;

void func_ov17_022A4CA0(u8 *p);
void func_ov17_022A4CE4(void);
void func_ov17_022A55D8(s32 mode);
void func_ov17_022A5918(s32 a, s32 b);
void func_ov17_022A5AEC(void);
void func_ov17_022A5B88(void);
void func_ov17_022A5BC4(void);
void func_ov17_022A616C(void);
void func_ov17_022A6210(s32 a, u16 b, void *c, void *d, void *e); /* b: u16, 022A5BC4 loads it with ldrh (+0x498) */
void func_ov17_022A6388(s32 a, s32 b, s32 c, void *d, s32 e);
void func_ov17_022A64A0(s16 a, u16 b);
void func_ov17_022A6520(s32 a, s32 c, s32 b);
s32 func_ov17_022A65FC(void);
void func_ov17_022A6618(s16 a, u16 b); /* a: s16, the caller 022A5918 extends with asr (ROM +0x150) */
void func_ov17_022A6648(void *thread);
void func_ov17_022A6694(void);
void func_ov17_022A7098(void);
void func_ov17_022A710C(s16 a, s16 b, s16 c);
void func_ov17_022A7170(void);
void func_ov17_022A7798(u8 a, s32 b, void *c);
void func_ov17_022A7884(s32 a, s32 b);
s32 func_ov17_022A7970(s32 a, s32 b, u16 *c);
s32 func_ov17_022A7AE0(void);
void func_ov17_022A7B14(s32 a, s32 b, u16 c, u16 d);
void func_ov17_022A7B5C(u16 *a, s32 b, u16 c);
void func_ov17_022A7BA4(void);

/* .rodata 0x022A7C24-0x022A7CEC */
const Rect16 D_022A7C24 = { 0, 0, 32, 2 };
/* Second table of the same shape; no body of this file reads it. It is part of the 0x68 bytes that file_map.json gives
   to 022A7C24: with one 0x68 object the size order would put it behind 022A7C8C. */
const E8 data_022A7C2C[4][3] = {
    { { { 351, 35, 56, 154 } }, { { 157, 20, 128, 144 } }, { { 260, 35, 208, 140 } } },
    { { { 291, 35, 48, 140 } }, { { 157, 20, 128, 144 } }, { { 307, 35, 208, 140 } } },
    { { { 299, 35, 56, 144 } }, { { 157, 20, 128, 144 } }, { { 199, 35, 208, 144 } } },
    { { { 329, 35, 48, 140 } }, { { 157, 20, 128, 144 } }, { { 313, 35, 208, 140 } } },
};
const E8 D_022A7C8C[4][3] = {
    { { { 350, 35, 48, 140 } }, { { 156, 20, 128, 144 } }, { { 302, 35, 208, 140 } } },
    { { { 197, 35, 48, 140 } }, { { 156, 20, 128, 144 } }, { { 305, 35, 208, 140 } } },
    { { { 172, 35, 60, 148 } }, { { 156, 20, 128, 144 } }, { { 333, 35, 196, 140 } } },
    { { { 226, 35, 56, 144 } }, { { 156, 20, 128, 144 } }, { { 331, 35, 208, 160 } } },
};
/* .data 0x022A7D00-0x022A7E00: five window blocks of 0x30 bytes. Equal sizes: this order of definition gives the
   ROM's order. */
u32 data_022A7D60[12] = {
    1, 2, 6, 0,
    0, 8, 13, 10,
    0, 0xffff0048, 0xffff, 0,
};
u32 data_022A7D30[12] = {
    0, 0, 0, 0,
    0, 0, 32, 4,
    0, 0xffff0040, 0xffff, 0,
};
u32 data_022A7D00[12] = {
    0, 1, 18, 0,
    0, 24, 10, 6,
    0, 0xffff0012, 0xffff, 0,
};
u32 data_022A7D90[12] = {
    1, 16, 6, 0,
    16, 8, 14, 14,
    0, 0xffff0090, 0xffff, 0,
};
Ov17Blk D_022A7DC0 = { {
    0x2001, 0, 0, 0,
    0, 0, 32, 24,
    0, 0xffff0120, 0xffff, 0,
} };
/* .bss 0x022A7E00: ids of the four tasks (022A4CE4, 022A5BC4, 022A7170, 022A6694); 0 = none. */
s32 D_022A7E00[4];

/* 0x022A4CA0 */
void func_ov17_022A4CA0(u8 *p)
{
    s32 z = 0;
    u8 *r = sub_02082320(func_ov17_022A4CE4, 299);
    *(s32 *)(r + 0x1c) = z;
    *(u16 *)(r + 0x20) = z;
    *(u16 *)(r + 0x22) = *(u16 *)(p + 2);
    D_022A7E00[0] = sub_020824b8(r);
}

/* 0x022A4CE4 */
void func_ov17_022A4CE4(void)
{
    Ov17Mid *p;
    s32 r;
    u16 *a;
    u16 *b;
    u16 *c;
    u8 *o;
    u8 buf[0x18];

    p = (Ov17Mid *)sub_0208245c();
    if (sub_0202de1c() == -1) {
        return;
    }
    if (p->h20 != 0) {
        p->h20--;
        return;
    }
    switch (p->f1c) {
    case 0:
        p->f3c = 0;
        p->h24 = 0;
        p->f50 = 0;
        sub_0207ac0c();
        sub_0207ac30();
        sub_0202de40();
        sub_0202de5c();
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202eb88(0xf);
        sub_0204e848(0, 1);
        sub_0203d43c();
        sub_0204ef08(1, -1, 0xf);
        sub_0204ef08(2, -1, 0xf);
        sub_0204ef08(0, -1, 0xe);
        sub_0204a3fc(0xfc, buf);
        p->f28 = sub_0204b20c(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        func_ov17_022A5B88();
        p->f1c = p->f1c + 1;
        return;

    case 1:
        if (func_ov17_022A65FC() != 0x1f4) {
            return;
        }
        p->h38 = sub_0204e95c(0x102, -1, 5);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x300, 0, 0, 4);
        p->f1c = 0x1f4;
        return;

    case 0x1f4:
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        func_ov17_022A55D8(0);
        p->h24 = 0;
        p->h40 = -1;
        p->f44 = 0x18;
        p->f48 = p->f3c * 16 + 0x38;
        p->f5c = sub_0202a7c4(0, p->f3c, func_ov17_022A5918);
        sub_0202b93c(0x18, 0x38, 0x58, 0x10, 0, p->f5c);
        sub_0202b93c(0x18, 0x48, 0x58, 0x10, 0, p->f5c);
        sub_0202b93c(0x18, 0x58, 0x58, 0x10, 0, p->f5c);
        sub_0202b93c(0x18, 0x68, 0x58, 0x10, 0, p->f5c);
        sub_0202ba14(sub_020502a0(p->f34, 6), 8, p->f5c);
        sub_0202ba14(sub_020502a0(p->f34, 7), 8, p->f5c);
        p->f1c = 0x258;
        return;

    case 0x258:
        switch (p->h40) {
        case 0:
        case 1:
        case 2:
        case 3:
            sub_0202b404(p->f5c);
            p->h20 = 0x14;
            p->f1c = 0x2bc;
            return;
        case 0x270f:
            sub_0202b404(p->f5c);
            func_ov17_022A55D8(1);
            p->f1c = 0x320;
            return;
        case -1:
        default:
            break;
        }
        break;

    case 0x2bc:
        if (func_ov17_022A65FC() != 0x1f4) {
            return;
        }
        func_ov17_022A55D8(1);
        a = sub_0203d440(0x2344);
        b = sub_0203d440(0x2345);
        c = sub_0203d440(0x2346);
        p->f60 = sub_0202d068(7, a, b, c, 7, 0xf, 4);
        p->f1c = p->f1c + 1;
        return;

    case 0x2bd:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                p->f1c = 0x1f4;
            }
            return;
        }
        p->f64 = (s16 *)&D_022A7C8C[0][p->h40 * 3];
        p->f1c = 0x384;
        return;

    case 0x320:
        if (func_ov17_022A65FC() != 0x1f4) {
            return;
        }
        a = sub_0203d440(0x2347);
        b = sub_0203d440(0x2348);
        c = sub_0203d440(0x2349);
        p->f60 = sub_0202d068(7, a, b, c, 7, 0xf, 4);
        p->f1c = p->f1c + 1;
        return;

    case 0x321:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                p->f1c = 0x1f4;
            }
            return;
        }
        p->h40 = -1;
        p->f1c = 0x2710;
        return;

    case 0x384:
        func_ov17_022A6210(p->h40, 2, p->f50, p->f54, p->f58);
        o = (u8 *)sub_02032b4c(sub_02030c64(p->f64[4]));
        sub_02033000(*(s32 *)o);
        SetDigimonLevel(o, p->f64[5]);
        sub_02058898(1, 1, 8, o + 8);
        sub_020588f8(*(s32 *)o);
        sub_02058854();
        sub_020588d4(5, 4);
        sub_020586dc();
        p->f54 = o + 8;
        p->f1c = p->f1c + 1;
        return;

    case 0x385:
        if (sub_02058700() != 1) {
            return;
        }
        func_ov17_022A6210(p->h40, 1, p->f50, p->f54, p->f58);
        o = (u8 *)sub_02032b4c(sub_02030c64(p->f64[0]));
        sub_02033000(*(s32 *)o);
        SetDigimonLevel(o, p->f64[1]);
        sub_02058898(1, 1, 8, o + 8);
        sub_020588f8(*(s32 *)o);
        sub_02058854();
        sub_020588d4(5, 4);
        sub_020586dc();
        p->f50 = o + 8;
        p->f1c = p->f1c + 1;
        return;

    case 0x386:
        if (sub_02058700() != 1) {
            return;
        }
        func_ov17_022A6210(p->h40, 4, p->f50, p->f54, p->f58);
        o = (u8 *)sub_02032b4c(sub_02030c64(p->f64[8]));
        sub_02033000(*(s32 *)o);
        SetDigimonLevel(o, p->f64[9]);
        sub_02058898(1, 1, 8, o + 8);
        sub_020588f8(*(s32 *)o);
        sub_02058854();
        sub_020588d4(5, 4);
        sub_020586dc();
        p->f58 = o + 8;
        p->f1c = p->f1c + 1;
        return;

    case 0x387:
        if (sub_02058700() != 1) {
            return;
        }
        func_ov17_022A6210(p->h40, 7, p->f50, p->f54, p->f58);
        p->h20 = 0x3c;
        p->f1c = 0x2710;
        return;

    case 0x2710:
        if (func_ov17_022A65FC() != 0x1f4) {
            return;
        }
        sub_0204cd5c(0, 0x100, 0, 1, 1);
        sub_0204cd5c(0x900, 0x100, 0, 1, 1);
        sub_0204cd5c(0xa00, 0x800, 0, 1, 1);
        sub_0204cdb4(0, 0x100, 0, 1, 1);
        sub_0204cdb4(0x900, 0x100, 0, 1, 1);
        sub_0204cdb4(0xa00, 0x800, 0, 1, 1);
        p->f1c = p->f1c + 1;
        return;

    case 0x2711:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_0203e8ec((s32)0xffff8019, p->h40);
        func_ov17_022A616C();
        func_ov17_022A5AEC();
        sub_0203e548();
        return;

    default:
        return;
    }
}

/* 0x022A55D8 */
void func_ov17_022A55D8(s32 mode)
{
    u8 *self;
    Blk64 blk;
    u16 *t;
    s32 i;

    self = (u8 *)sub_02082478(D_022A7E00[0]);

    switch (mode) {
    case 0:
        *(Blk64 *)&blk = *(Blk64 *)data_022A7D30;
        *(s16 *)&blk = 1;
        ((u8 *)&blk)[12] = *(s16 *)(self + 0x38);
        *(s32 *)(self + 0x2C) = sub_0204f510(&blk);

        *(Blk64 *)&blk = *(Blk64 *)data_022A7D90;
        ((u8 *)&blk)[12] = *(s16 *)(self + 0x38);
        *(s32 *)(self + 0x30) = sub_0204f510(&blk);

        *(Blk64 *)&blk = *(Blk64 *)data_022A7D60;
        ((u8 *)&blk)[12] = *(s16 *)(self + 0x38);
        *(s32 *)(self + 0x34) = sub_0204f510(&blk);

        t = sub_0203d440(0x233B);
        sub_02051724(*(s32 *)(self + 0x2C), 0, 1, 0x20, 2, t, 0, 0, 0x84);

        t = sub_0203d440(0x2339);
        sub_02051724(*(s32 *)(self + 0x34), 3, 1, 9, 8, t, 0, 2, 0x80);

        t = sub_0203d440((s16)(*(s32 *)(self + 0x3C) + 0x33C + 0x2000));
        sub_02051724(*(s32 *)(self + 0x30), 1, 1, 0xC, 0xC, t, 0, 2, 0x80);

        sub_0205014c(0x16F, 0x38, 0xC0, 1, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), 6);
        sub_0205014c(0x16E, 0x10, 0xC0, 1, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), 7);
        sub_0205014c(0x15F, 0x3E7, 0x3E7, 3, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), 1);
        sub_0205014c(0x15F, 0x3E7, 0x3E7, 3, 0, 0x40, 1, 2, *(s32 *)(self + 0x34), 0);

        for (i = 0; i < 4; i++) {
            sub_0205014c(0x203, 0x18, 0x37 + i * 0x10, 2, 0, 0x40, 1, 0, *(s32 *)(self + 0x34), (s8)(i + 2));
        }
        break;
    case 1:
        sub_0204f99c(*(s32 *)(self + 0x30));
        sub_0204f99c(*(s32 *)(self + 0x34));
        sub_0204f99c(*(s32 *)(self + 0x2C));
        break;
    }
}

/* 0x022A5918 */
void func_ov17_022A5918(s32 a, s32 b)
{
    u8 *r;
    s32 cur;
    s32 u;
    u16 *t;

    r = sub_02082478(D_022A7E00[0]);
    if (*(s32 *)(r + 0x1c) != 0x258 || *(s16 *)(r + 0x40) != -1) {
        return;
    }
    cur = (s16)*(s32 *)(r + 0x3c);
    u = sub_02080abc();
    if ((u & 1) == 0) {
        if (sub_0202bf7c(sub_020502a0(*(s32 *)(r + 0x34), 6)) == 0) {
            if (sub_0208117c() == 0 || a < 0 || a >= 4) {
                goto other;
            }
        }
    }
    sub_0204bfa4(1);
    cur = b;
    *(s16 *)(r + 0x40) = b;
    goto done;
other:
    if ((u & 2) != 0 || sub_0202bf7c(sub_020502a0(*(s32 *)(r + 0x34), 7)) != 0) {
        sub_0204bfa4(3);
        *(s16 *)(r + 0x40) = 0x270f;
    } else if (a >= 0 && a < 4) {
        cur = a;
    }
done:
    if (cur != *(s32 *)(r + 0x3c) || *(u16 *)(r + 0x24) != 0) {
        *(s32 *)(r + 0x3c) = cur;
        t = sub_0203d440((s16)(*(s32 *)(r + 0x3c) + 0x33c + 0x2000));
        sub_02051724(*(s32 *)(r + 0x30), 1, 1, 0xc, 0xc, t, 0, 2, 0x80);
        func_ov17_022A6618(*(s32 *)(r + 0x3c), 0);
        *(u16 *)(r + 0x24) = 0;
    }
    if (*(s16 *)(r + 0x40) != -1) {
        *(s32 *)(r + 0x48) = *(s32 *)(r + 0x3c) * 0x10 + 0x38;
    } else {
        *(s32 *)(r + 0x48) = *(s32 *)(r + 0x48) + (*(s32 *)(r + 0x3c) * 0x10 + 0x38 - *(s32 *)(r + 0x48)) / 2;
    }
    sub_02050304(*(s32 *)(r + 0x34), 1, *(s32 *)(r + 0x44), *(s32 *)(r + 0x48));
    sub_02050304(*(s32 *)(r + 0x34), 0, *(s32 *)(r + 0x44) + 0x58, *(s32 *)(r + 0x48));
}

/* 0x022A5AEC */
void func_ov17_022A5AEC(void)
{
    u8 *r;
    if (D_022A7E00[0] == 0) {
        return;
    }
    r = sub_02082478(D_022A7E00[0]);
    sub_0204b99c(3, (u16)*(s32 *)(r + 0x28));
    sub_0204f99c(*(s32 *)(r + 0x2c));
    sub_0204f99c(*(s32 *)(r + 0x30));
    sub_0204f99c(*(s32 *)(r + 0x34));
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(0);
    sub_0204f384(*(s16 *)(r + 0x38));
    sub_021fd070(0);
    sub_021fd194();
    sub_020823d8(r);
    sub_0202a610(1);
    sub_0203d524();
    D_022A7E00[0] = 0;
}

/* 0x022A5B88 */
void func_ov17_022A5B88(void)
{
    s32 z = 0;
    u8 *r = sub_02082320(func_ov17_022A5BC4, 300);
    *(s32 *)(r + 0x1c) = z;
    *(u16 *)(r + 0x20) = z;
    *(s16 *)(r + 0x3e) = z - 1;
    D_022A7E00[1] = sub_020824b8(r);
}

/* 0x022A5BC4 */
void func_ov17_022A5BC4(void)
{
    Ov17Ctl *o;
    u8 l48[0x18];
    Ov17Blob blob;
    s32 sb;
    s32 fp;
    s32 r8i;
    s32 r5;
    Ov17R *p;

    o = (Ov17Ctl *)sub_0208245c();
    if (o->h20 != 0) {
        o->h20--;
        return;
    }

    switch (o->f1c) {
    case 0:
        o->h46 = 0;
        o->h42 = 0;
        o->h44 = -1;
        o->h38 = -1;
        sub_0203d43c();
        sub_0204e82c(0, 1);
        sub_0202a610(2);
        sub_021fc2a8();
        sub_021fc63c(0x200, -1);
        sub_02060440(0x100);
        sub_0204edbc(1, -1, 0xf);
        sub_0204edbc(0, -1, 0xe);
        sub_0204edbc(5, -1, 0xf);
        o->f1c++;
        return;

    case 1:
        sub_0204a3fc(0xfa, l48);
        o->f24 = sub_0204b184(l48, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        o->h22 = (s16)sub_0204e8d4(0x102, -1, 5);
        blob = *(Ov17Blob *)data_022A7D30;
        blob.h0 = 0;
        blob.b0c = (u8)o->h22;
        o->f28 = sub_0204f510(&blob);
        for (sb = 0; sb < 3; sb++) {
            blob = *(Ov17Blob *)data_022A7D00;
            blob.b0c = (u8)o->h22;
            blob.w4 += sb * 10;
            o->arr2c[sb] = sub_0204f510(&blob);
            p = (Ov17R *)sub_0204fbdc(o->arr2c[sb]);
            sub_0205014c(0x93, p->x0e * 8 + 0x28, p->x10 * 8 + 0x18, 1, 0, 0x40, 1, 0, o->arr2c[sb], 0);
            sub_0205014c(0x93, p->x0e * 8 + 0x28, p->x10 * 8 + 0x18, 1, 0, 0x40, 1, 0, o->arr2c[sb], 1);
            sub_0205014c(0x1ef, p->x0e * 8 + 0x28, p->x10 * 8 + 0x18, 1, 0, 0x40, 1, 0, o->arr2c[sb], 2);
        }
        for (fp = 0; fp < 4; fp++) {
            for (r8i = 0; r8i < 3; r8i++) {
                sub_02060f88(sub_02030698(D_022A7C8C[0][fp * 3 + r8i].v[0]), 0x3e7, 0x3e7, (u16)(fp * 3 + r8i), fp * 3 + r8i);
                sub_02066dcc(fp * 3 + r8i, 0);
            }
        }
        o->f1c++;
        return;

    case 2:
        func_ov17_022A6210(0, 0, 0, 0, 0);
        o->f1c++;
        return;

    case 3:
        func_ov17_022A64A0(0, 0);
        sub_0202e268(0, 0x32);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x300, 0, 0, 4);
        o->f1c++;
        return;

    case 4:
        if (sub_0204cf78(-1) != 0) o->f1c = 0x1f4;
        return;

    case 0x1f4:
        if (o->h3e == -1) return;
        o->h40 = o->h3e;
        func_ov17_022A6210(o->h40, o->h42, 0, 0, 0);
        for (r5 = 0; r5 < 3; r5++) {
            sub_021fd258(r5, 0);
        }
        o->c48 = 0;
        o->f1c++;
        return;

    case 0x1f5:
        o->c48++;
        if (o->c48 <= 3) return;
        o->f1c++;
        return;

    case 0x1f6:
        func_ov17_022A6520(o->h40, o->h42 & 2, 1);
        o->f1c++;
        return;

    case 0x1f7:
        func_ov17_022A6520(o->h40, o->h42 & 1, 0);
        func_ov17_022A6520(o->h40, o->h42 & 4, 2);
        o->h44 = o->h40;
        o->h46 = o->h42;
        o->h3e = -1;
        o->f1c = 0x1f4;
        return;

    case 10000:
        return;
    }
}

/* 0x022A616C */
void func_ov17_022A616C(void)
{
    u8 *r = sub_02082478(D_022A7E00[1]);
    sub_0204f99c(*(s32 *)(r + 0x28));
    sub_0204f99c(*(s32 *)(r + 0x2c));
    sub_0204f99c(*(s32 *)(r + 0x30));
    sub_0204f99c(*(s32 *)(r + 0x34));
    sub_0204f208(1);
    sub_0204f208(0);
    sub_0204f208(5);
    sub_0204f384(*(s16 *)(r + 0x22));
    sub_0204b934(3, (u16)*(s32 *)(r + 0x24));
    sub_0203d524();
    sub_0207ac0c();
    sub_02061c68();
    sub_020604e8();
    sub_021fd070(0);
    sub_021fd194();
    sub_0202e450();
    sub_020823d8(r);
    D_022A7E00[1] = 0;
}

/* 0x022A6210 */
void func_ov17_022A6210(s32 a, u16 b, void *c, void *d, void *e)
{
    s16 *p;
    u8 *r;
    u16 *v;
    s32 i;
    s32 m;
    s32 a3;
    s16 *q;
    r = sub_02082478(D_022A7E00[1]);
    p = (s16 *)D_022A7C8C[a];
    v = sub_0203d440((s16)(a + 0x2340));
    sub_02051724(*(s32 *)(r + 0x28), 0, 1, 0x20, 2, v, 0, 0, 0x84);
    i = 0;
    do {
        q = (s16 *)sub_02062338(i);
        q[1] = 0x3e7;
        i++;
        q[3] = 0x3e7;
    } while (i < 12);
    a3 = a * 3;
    func_ov17_022A6388(*(s32 *)(r + 0x2c), p[0], p[1], c, a3);
    func_ov17_022A6388(*(s32 *)(r + 0x30), p[4], p[5], d, a3 + 1);
    func_ov17_022A6388(*(s32 *)(r + 0x34), p[8], p[9], e, a3 + 2);
    i = 0;
    m = 1;
    do {
        if (b & m) {
            sub_021fec18(i, 2, 0);
            sub_021fdaa0(i, 0, 0);
        } else {
            sub_021fec18(i, 3, 0);
            sub_021fdaa0(i, 1, 0);
        }
        i++;
        m = (m & 0x7fff) << 1;
    } while (i < 3);
}

/* 0x022A6388 */
void func_ov17_022A6388(s32 a, s32 b, s32 c, void *d, s32 e)
{
    u16 buf[16];
    u8 *base;
    u8 *dat;
    u8 *ptr;
    base = sub_02032ba4(b);
    if (d == 0) {
        d = sub_0203d720((s16)b);
    }
    dat = sub_0204fbdc(a);
    sub_02051724(a, 1, 3, 8, 2, d, 0, 1, 0);
    sub_0203d86c(c, 2, buf, 0);
    sub_02051724(a, 8, 2, 2, 1, buf, 0x10, 5, 2);
    ptr = sub_02062338(e);
    *(s16 *)(ptr + 2) = *(s16 *)(dat + 0xe) * 8 + 0x10;
    *(s16 *)(ptr + 6) = *(s16 *)(dat + 0x10) * 8 + 0x14;
    sub_02050368(a, 0, sub_02030714(b) + 0x12);
    sub_02050368(a, 1, *(u8 *)(base + 3));
}

/* 0x022A64A0 */
void func_ov17_022A64A0(s16 a, u16 b)
{
    s32 bit;
    s32 i;
    u8 *r = sub_02082478(D_022A7E00[1]);
    if (*(s16 *)(r + 0x44) == a && *(u16 *)(r + 0x46) == b) {
        return;
    }
    for (i = 0; i < 3; i++) {
        sub_021fd258(i, 0);
    }
    i = 0;
    bit = 1;
    do {
        func_ov17_022A6520(a, b & bit, i);
        i++;
        bit = (bit & 0x7fff) << 1;
    } while (i < 3);
}

/* 0x022A6520 */
void func_ov17_022A6520(s32 a, s32 c, s32 b)
{
    const E8 *p; s32 v;
    sub_02082478(D_022A7E00[1]);
    p = D_022A7C8C[a];
    v = sub_020306dc(p[b].v[0]);
    sub_021fc7d0((u16)v, p[b].v[2], p[b].v[3], (u16)(b + 3), b, 0, 0, 0, 0);
    sub_021fd8f4(b, 0x10, 0);
    if (c != 0) {
        sub_021fec18(b, 2, 0);
        sub_021fdaa0(b, 0, 0);
        return;
    }
    sub_021fec18(b, 3, 0);
    sub_021fdaa0(b, 1, 0);
}

/* 0x022A65FC */
s32 func_ov17_022A65FC(void)
{
    u8 *r = sub_02082478(D_022A7E00[1]);
    return *(s32 *)(r + 0x1c);
}

/* 0x022A6618 */
void func_ov17_022A6618(s16 a, u16 b)
{
    u8 *r = sub_02082478(D_022A7E00[1]);
    *(u16 *)(r + 0x3e) = a;
    *(u16 *)(r + 0x42) = b;
    *(s32 *)(r + 0x1c) = 500;
}

/* 0x022A6648: 0203F360 calls it through the table 0211DA7C with the script thread, which it does not read */
void func_ov17_022A6648(void *thread)
{
    u8 *r = sub_02082320(func_ov17_022A6694, 0x108);
    D_022A7E00[3] = sub_020824b8(r);
    *(u16 *)(r + 0x1c) = 0;
    *(u16 *)(r + 0x1e) = 0;
    sub_0202ea98(0xc34);
    sub_020537a0(3);
}

/* 0x022A6694 */
void func_ov17_022A6694(void)
{
    MenuState *s = sub_0208245c();

    if (s->timer != 0) {
        s->timer = s->timer - 1;
        return;
    }

    switch (s->state) {
    case 0:
        sub_0204ef08(2, -1, 15);
        sub_020603f0();
        sub_0204e848(0, 1);
        s->f44 = sub_0203e908(-32736);
        s->f28 = (sub_0202eafc(0xc3b) != 0) ? 1 : 0;
        s->f29 = 0;
        s->f2a = 0;
        s->f4c = 0;
        func_ov17_022A710C(9, 14, 1);
        s->state = s->state + 1;
        return;
    case 1:
        s->f4c = s->f4c - 1;
        if (s->f4c <= -15) {
            s->timer = 20;
            s->state = 0x1f4;
        }
        sub_0204c98c(0, 0x90, s->f4c);
        sub_0204c214();
        return;
    case 0x1f4:
        func_ov17_022A7B14(0x2355, s->f28, 1, 14);
        s->state = s->state + 1;
        return;
    case 0x1f5:
        s->res = func_ov17_022A7AE0();
        s->f28 = s->res;
        switch (s->res) {
        case -1:
            break;
        case 0:
            sub_0204bfa4(1);
            if (s->f44 == 0) {
                s->state = 0x258;
                return;
            }
            s->f48 = sub_0203d714(g_ov17_02101110,0x17);
            s->f42 = 0x258;
            s->state = 0x258 + 0x1f4;
            return;
        case 1:
            sub_0204bfa4(1);
            if (s->f44 != 0) {
                sub_0203e8ec(-32734, 1);
                s->state = 0x2710;
                return;
            }
            s->f42 = 0x1f4;
            s->f48 = sub_0203d714(g_ov17_02101110,0x16);
            s->state = 0x44c;
            return;
        case 2:
            sub_0204bfa4(1);
            s->f29 = 0;
            s->state = 0x320;
            return;
        case 3:
        case 0x270f:
            sub_0204bfa4(3);
            sub_0203e8ec(-32734, -1);
            s->res = 0x270f;
            s->state = 0x270f + 1;
            return;
        }
        break;
    case 0x258:
        func_ov17_022A7B14(0x2358, 0, 8, 14);
        s->state = s->state + 1;
        return;
    case 0x259:
        s->res = func_ov17_022A7AE0();
        switch (s->res) {
        case -1:
            return;
        case 0:
        case 1:
            sub_0202e748();
            sub_020339e4(s->res);
            s->timer = 0x1e;
            s->state = s->state + 1;
            return;
        case 0x270f:
            s->f28 = 0;
            s->state = 0x1f4;
            return;
        }
        return;
    case 0x25a:
        func_ov17_022A7BA4();
        sub_02058898(0, 1, 5, (u16 *)g_021357C8.name);
        sub_02058854();
        sub_020588d4(9, 0);
        sub_020586dc();
        s->state = s->state + 1;
        return;
    case 0x25b:
        if (sub_02058700() == 0) {
            return;
        }
        sub_0203e8ec(-32734, 0);
        s->timer = 0x10;
        s->state = 0x10 + 0x2700;
        return;
    case 0x320:
        func_ov17_022A7B14(0x2356, s->f29, 5, 14);
        s->state = s->state + 1;
        return;
    case 0x321:
        s->res = func_ov17_022A7AE0();
        s->f29 = s->res;
        switch (s->res) {
        case 0:
            sub_0203e8ec(-32734, 0x64);
            s->state = 0x2710;
            break;
        case 1:
            if (s->f44 != 0) {
                sub_0204bfa4(1);
                sub_0203e8ec(-32734, 0x66);
                s->state = 0x2710;
            } else {
                s->state = s->state + 1;
            }
            break;
        case 2:
            if (s->f44 != 0) {
                sub_0204bfa4(1);
                sub_0203e8ec(-32734, 0x65);
                s->state = 0x2710;
            } else {
                s->state = s->state + 1;
            }
            break;
        case 3:
            if (s->f44 != 0) {
                if (sub_0208023c() < 0x10) {
                    s->state = 0x3e8;
                } else {
                    s->f42 = 0x320;
                    s->f48 = sub_0202e574(0xc7);
                    s->state = 0x44c;
                }
            } else {
                s->state = s->state + 1;
            }
            break;
        case 4:
            if (s->f44 != 0) {
                func_ov17_022A7BA4();
                s->state = 0x32a;
            } else {
                s->state = s->state + 1;
            }
            break;
        case 5:
        case 0x270f:
            sub_0204bfa4(3);
            s->f28 = 2;
            s->state = 0x1f4;
            break;
        }
        s->timer = 2;
        return;
    case 0x322:
        s->f42 = 0x320;
        s->f48 = sub_0203d714(g_ov17_02101110,0x16);
        s->state = 0x44c;
        return;
    case 0x32a:
        sub_02058898(0, 1, 5, (u16 *)g_021357C8.name);
        sub_02058854();
        sub_020588d4(9, 0);
        sub_020586dc();
        s->state = s->state + 1;
        return;
    case 0x32b:
        if (sub_02058700() == 0) {
            return;
        }
        sub_02049a70();
        sub_02049acc();
        sub_020d3598(1, 4, 10, -1);
        s->state = s->state + 1;
        return;
    case 0x32c:
        if (sub_020d3618() != 1) {
            return;
        }
        sub_02049a58();
        sub_02049ab4();
        func_ov17_022A710C(9, 14, 1);
        s->state = 0x1f4;
        return;
    case 0x3e8:
        func_ov17_022A7B14(0x2357, s->f2a, 1, 14);
        s->state = s->state + 1;
        return;
    case 0x3e9:
        s->res = func_ov17_022A7AE0();
        switch (s->res) {
        case -1:
            break;
        case 0:
            sub_0204bfa4(1);
            sub_0203e8ec(-32734, 0x67);
            s->state = 0x2710;
            return;
        case 1:
            sub_0204bfa4(1);
            sub_0203e8ec(-32734, 0x68);
            s->state = 0x2710;
            return;
        case 2:
        case 0x270f:
            sub_0204bfa4(3);
            s->state = 0x320;
            return;
        }
        break;
    case 0x44c:
        func_ov17_022A7B5C(s->f48, 2, 4);
        s->state = s->state + 1;
        return;
    case 0x44d:
        if (sub_0208117c() == 0) {
            if ((sub_02080abc() & 1) == 0) {
                return;
            }
        }
        sub_0204bfa4(1);
        s->timer = 0x1e;
        s->state = s->f42;
        return;
    case 0x2710:
        s->f4c = s->f4c + 1;
        if (s->f4c >= 0) {
            func_ov17_022A7BA4();
            if (s->res != 0x270f) {
                sub_0204cd5c(0, 0x100, 0, 1, 1);
                sub_0204cd5c(0x900, 0x100, 0, 1, 1);
                sub_0204cd5c(0xa00, 0x800, 0, 1, 1);
                sub_0204cdb4(0, 0x100, 0, 1, 1);
                sub_0204cdb4(0x900, 0x100, 0, 1, 1);
                sub_0204cdb4(0xa00, 0x800, 0, 1, 1);
            }
            s->state = s->state + 1;
            return;
        }
        sub_0204c98c(0, 0x90, s->f4c);
        sub_0204c214();
        return;
    case 0x2711:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        if (s->res != 0x270f) {
            sub_0202de40();
            sub_0202de5c();
        }
        func_ov17_022A7098();
        return;
    }
}

/* 0x022A7098 */
void func_ov17_022A7098(void)
{
    u8 *r;
    if (sub_020537c8(3) == 0) {
        return;
    }
    r = sub_02082478(D_022A7E00[3]);
    if (*(u8 *)(r + 0x27) != 0xff) {
        sub_0204f99c(*(u8 *)(r + 0x27));
    }
    sub_0204f384(*(s8 *)(r + 0x24));
    sub_0204f25c(0);
    sub_0204f25c(2);
    sub_02060524();
    sub_020823d8(r);
    sub_0202ea00(0xc34);
    sub_020537b4(3);
}

/* 0x022A710C */
void func_ov17_022A710C(s16 a, s16 b, s16 c)
{
    s32 z = 0;
    u8 *r;
    if (D_022A7E00[2] != 0) {
        return;
    }
    r = sub_02082320(func_ov17_022A7170, 300);
    *(s32 *)(r + 0x1c) = z;
    *(u16 *)(r + 0x20) = z;
    *(s32 *)(r + 0x3c) = z - 1;
    *(s16 *)(r + 0x4c) = a;
    *(s16 *)(r + 0x4e) = b;
    *(s16 *)(r + 0x50) = c;
    D_022A7E00[2] = sub_020824b8(r);
}

/* 0x022A7170 */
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
        sub_0205014c(0x26d, 0x3e7, 0x3e7, p->h50, 0, 0x3f, 1, 0, p->f2c, 0);
        sub_02050378(p->f2c, 0, 0, 0);
        sub_0205014c(0x15a, 0x3e7, 0x3e7, p->h50 + 1, 0, 0x3f, 1, 0, p->f2c, 1);
        sub_0205014c(0x212, 0x3e7, 0x3e7, p->h50 + 2, 0, 0x40, 0, 0, p->f2c, 2);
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
            r7 = func_ov17_022A7970(p->f2c, p->h24, p->f48);
            sub_02050304(p->f2c, 1, 0x78, 0xb8);
        } else {
            r7 = func_ov17_022A7970(p->f2c, p->h24, sub_0203d440(p->f3c));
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
            p->f58 = sub_0202a7c4(0, p->f34, func_ov17_022A7884);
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
            p->f58 = sub_0202a7c4(0, 0, func_ov17_022A7798);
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
        func_ov17_022A7BA4();
        return;

    default:
        return;
    }
}

/* 0x022A7798 */
/* (s16) at both sub_0204c98c calls: the ROM extends the value here; the parameter itself is wide (ov02 022444F4). */
void func_ov17_022A7798(u8 a, s32 b, void *c)
{
    s32 t;
    s32 i;
    R022A7798 *r;
    s32 fl;
    fl = sub_02080abc();
    r = sub_02082478(D_022A7E00[2]);
    if (r->w54 != -1) {
        return;
    }
    t = sub_0202b8b0(c);
    if (fl & 2) {
        r->w54 = 0x270f;
        sub_0204bfa4(3);
    } else {
        if (t > -1) {
            r->w54 = t;
            sub_0204bfa4(1);
        }
    }
    if (r->w34 == b) {
        return;
    }
    for (i = 0; i < 2; i++) {
        sub_02062370(r->ids[i]);
        sub_0204c98c((s16)(i * 0x10 + 0xa00), 0x10, -15);
    }
    sub_0204c98c((s16)(b * 0x10 + 0xa00), 0x10, 0);
    sub_0204c214();
    r->w34 = b;
}

/* 0x022A7884 */
void func_ov17_022A7884(s32 a, s32 b)
{
    u8 *r;
    s32 u;
    s32 r5;
    u8 *q;
    r = sub_02082478(D_022A7E00[2]);
    if (r == 0) {
        return;
    }
    if (*(s32 *)(r + 0x1c) != 0x258 || *(s32 *)(r + 0x54) != -1) {
        return;
    }
    q = sub_0204fbdc(*(s32 *)(r + 0x2c));
    r5 = *(s32 *)(r + 0x34);
    u = sub_02080abc();
    if ((u & 1) || (sub_0208117c() != 0 && a >= 0)) {
        sub_0204bfa4(1);
        *(s32 *)(r + 0x54) = b;
    } else if (u & 2) {
        sub_0204bfa4(3);
        *(s32 *)(r + 0x54) = 0x270f;
    } else if (a >= 0) {
        r5 = a;
    }
    *(s32 *)(r + 0x34) = r5;
    sub_02050304(-*(s32 *)(r + 0x2c), 0, *(s16 *)(q + 0xe) * 8 + 0x20,
                 ((*(s16 *)(q + 0x10) + *(s16 *)(q + 0x14) - 1) * 8) - (*(s32 *)(r + 0x38) - r5) * 0x10);
}

/* 0x022A7970 */
s32 func_ov17_022A7970(s32 a, s32 b, u16 *c)
{
    Rect16 t;
    s32 n;
    s32 i;
    u8 *g;
    t = D_022A7C24;
    g = sub_0204fbdc(a);
    sub_0204fe74((u8)a, -1, -1, -1, -1, 0xffff);
    sub_0204fda8((u8)a, -1, -1, -1, -1, 0xffff);
    if (c != 0) {
        n = sub_0203db14(c);
        for (i = 0; i < n; i++) {
            sub_0204ff5c(a, b, t, 0,
                         *(s16 *)(g + 0x10) + *(s16 *)(g + 0x14) - (i + 1) * 2 - 1);
        }
        sub_02051724(a, 0, *(s16 *)(g + 0x10) + *(s16 *)(g + 0x14) - n * 2 - 1, 0x20, n << 1, c, 0, 0, 0x84);
    } else {
        n = 0;
    }
    sub_0204ff40(a);
    return n;
}

/* 0x022A7AE0 */
s32 func_ov17_022A7AE0(void)
{
    u8 *r;
    s32 res = -1;
    if (D_022A7E00[2] != 0) {
        r = sub_02082478(D_022A7E00[2]);
        if (*(s32 *)(r + 0x1c) == 500) {
            res = *(s32 *)(r + 0x54);
        }
    }
    return res;
}

/* 0x022A7B14 */
void func_ov17_022A7B14(s32 a, s32 b, u16 c, u16 d)
{
    u8 *r;
    if (D_022A7E00[2] == 0) {
        return;
    }
    r = sub_02082478(D_022A7E00[2]);
    *(s32 *)(r + 0x3c) = a;
    *(s32 *)(r + 0x40) = b;
    *(u16 *)(r + 0x44) = c;
    *(u16 *)(r + 0x6c) = d;
    *(s32 *)(r + 0x54) = -1;
}

/* 0x022A7B5C */
void func_ov17_022A7B5C(u16 *a, s32 b, u16 c)
{
    s32 z = 2;
    u8 *r;
    if (D_022A7E00[2] == 0) {
        return;
    }
    r = sub_02082478(D_022A7E00[2]);
    *(u16 **)(r + 0x48) = a;
    *(s32 *)(r + 0x40) = b;
    *(u16 *)(r + 0x44) = z;
    *(u16 *)(r + 0x6c) = c;
    *(s32 *)(r + 0x54) = z - 3;
}

/* 0x022A7BA4 */
void func_ov17_022A7BA4(void)
{
    Obj7BA4 *o;
    if (D_022A7E00[2] == 0) {
        return;
    }
    o = (Obj7BA4 *)sub_02082478(D_022A7E00[2]);
    if (o->w58 != 0) {
        sub_0202b404(o->w58);
    }
    sub_0204d044(o->w60);
    sub_02061d5c(o->w64);
    sub_02061d5c(o->w68);
    sub_0204f99c(o->w2C);
    sub_0204f25c(0);
    sub_0204f384(o->h24);
    sub_0202e464();
    sub_0203d524();
    sub_020823d8(o);
    D_022A7E00[2] = 0;
}
