/* Overlay 16, one source file, made from src\ov16\func_<ADDR>.c: 17 functions 0x022A4CA0-0x022A5EBC.
 * .data 0x022A5EC0-0x022A5F60, .bss 0x022A5F60-0x022A5F80. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_game.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/arm9_args.h"

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u16 f20;
    u16 f22;
    s16 f24;
    s16 f26;
    u16 f28;
    u16 f2a;
    u16 f2c;
} Ov16G4CA0;
typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u16 f20;
    u16 f22;
    s16 f24;
    s16 f26;
    u16 f28;
    u16 f2a;
    u16 f2c;
} Ov16G4D20;
typedef struct {
    u8 pad[0x1c];
    s32 state;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    s16 f28;
    s16 f2a;
    s16 f2c;
    s16 f2e;
} Ov16G4DA4;
typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u16 f20;
    u16 f22;
    s16 f24;
    s16 f26;
    u16 f28;
    u16 f2a;
    u16 f2c;
} Ov16G4EB0;
typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u16 f20;
    u16 f22;
    s16 f24;
    s16 f26;
    u16 f28;
    u16 f2a;
    u16 f2c;
} Ov16G4F30;
typedef struct {
    u8 pad[0x1c];
    s32 state;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    s16 f28;
    s16 f2a;
    s16 f2c;
    s16 f2e;
} Ov16G4FB4;
/* The task object of 022A5120 (created in 022A50E4); every function that gets it uses this one type. */
typedef struct Ov16Ctl {
    u8 pad00[0x1c];
    s32 f1c;
    u16 f20;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 f26;
    u8 f27;
    u8 f28;
    u8 f29;
    s16 f2a;
    s16 f2c;
    u8 pad2e[2];
    s32 f30;
} Ov16Ctl;
/* The 0x14 bytes that 022A5120 builds for 020E8FEC: it fills c[] with halfword stores (ROM 022A5120+0x484..0x490),
   the callee takes five words (shared Words5). One object, both views. */
typedef union Ov16S20 {
    struct {
        s32 a;
        s32 b;
        u16 c[4];
        s32 d;
    };
    Words5 words;
} Ov16S20;
typedef struct {
    u32 w[12];
} Blk64;

void func_ov16_022A4CA0(u16 a, u16 b, u16 c, u16 d);
void func_ov16_022A4D20(u16 a, u16 b, u16 c, u16 d);
void func_ov16_022A4DA4(void);
void func_ov16_022A4EB0(u16 a, u16 b, u16 c, u16 d);
void func_ov16_022A4F30(u16 a, u16 b, u16 c, u16 d);
void func_ov16_022A4FB4(void);
BOOL func_ov16_022A50AC(void);
BOOL func_ov16_022A50C8(void);
void func_ov16_022A50E4(void);
void func_ov16_022A5120(void);
void func_ov16_022A5844(s32 param_1, s32 param_2);
void func_ov16_022A5990(Ov16Ctl *p);
void func_ov16_022A5A68(Ov16Ctl *p);
void func_ov16_022A5A9C(Ov16Ctl *self);
void func_ov16_022A5DE4(Ov16Ctl *p);
void func_ov16_022A5E10(void);
s32 func_ov16_022A5EA0(void);

/* .data 0x022A5EC0-0x022A5F60: three window blocks. Equal sizes: this order of definition gives the ROM's order. */
u32 data_022A5EF0[12] = {
    0, 15, 6, 0,
    32, 48, 15, 11,
    0, 0xffff0068, 0xffff, 0,
};
u32 data_022A5EC0[12] = {
    0, 1, 2, 0,
    0, 24, 14, 20,
    0, 0xffff009a, 0xffff, 0,
};
u32 data_022A5F20[12] = {
    7, 0, 0, 0,
    0, 0, 0, 0,
    0, 0xffffffff, 0xffff, 0,
};
/* .bss 0x022A5F60: [0] id of the task of 022A5120, [1] and [2] ids of the two blend tasks; 0 = none. */
s32 D_022A5F60[3];

/* 0x022A4CA0 */
void func_ov16_022A4CA0(u16 a, u16 b, u16 c, u16 d)
{
    Ov16G4CA0 *p;
    s32 v;

    if (D_022A5F60[2] != 0) {
        return;
    }
    p = sub_02082320(func_ov16_022A4DA4, 0x12a);
    v = sub_020824b8(p);
    D_022A5F60[2] = v;
    p->f1c = 0;
    p->f20 = 0;
    p->f22 = 0;
    p->f28 = a;
    p->f2c = b;
    p->f24 = c;
    p->f26 = d;
    sub_0202e2e8(c, d, 0, 100);
}

/* 0x022A4D20 */
void func_ov16_022A4D20(u16 a, u16 b, u16 c, u16 d)
{
    Ov16G4D20 *p;
    s32 v;

    if (D_022A5F60[1] != 0) {
        return;
    }
    p = sub_02082320(func_ov16_022A4DA4, 0x12a);
    v = sub_020824b8(p);
    D_022A5F60[1] = v;
    p->f1c = 0;
    p->f20 = 0;
    p->f22 = 1;
    p->f28 = a;
    p->f2c = b;
    p->f24 = c;
    p->f26 = d;
    sub_0202e370(c, d, 0, 100);
}

/* 0x022A4DA4 */
void func_ov16_022A4DA4(void)
{
    Ov16G4DA4 *p;

    p = sub_0208245c();
    switch (p->state) {
    case 0:
        p->f2e = 0;
        p->f2a = p->f2c;
        p->state = 500;
        return;
    case 500:
        p->f2a = p->f2a - 1;
        if (p->f2a >= 0) {
            return;
        }
        if (p->f2e > 100) {
            p->state = 600;
        }
        p->f2e = p->f2e + p->f28;
        p->f2a = p->f2c;
        if (p->f22 & 1) {
            sub_0202e370(p->f24, p->f26, p->f2e, (s16)(100 - p->f2e));
        } else {
            sub_0202e2e8(p->f24, p->f26, p->f2e, (s16)(100 - p->f2e));
        }
        return;
    case 600:
        if (p->f22 & 1) {
            sub_0202e464();
            D_022A5F60[1] = 0;
        } else {
            sub_0202e450();
            D_022A5F60[2] = 0;
        }
        sub_020823d8(p);
        return;
    }
}

/* 0x022A4EB0 */
void func_ov16_022A4EB0(u16 a, u16 b, u16 c, u16 d)
{
    Ov16G4EB0 *p;
    s32 v;

    if (D_022A5F60[2] != 0) {
        return;
    }
    p = sub_02082320(func_ov16_022A4FB4, 0x12a);
    v = sub_020824b8(p);
    D_022A5F60[2] = v;
    p->f1c = 0;
    p->f20 = 0;
    p->f22 = 0;
    p->f28 = a;
    p->f2c = b;
    p->f24 = c;
    p->f26 = d;
    sub_0202e2e8(c, d, 100, 0);
}

/* 0x022A4F30 */
void func_ov16_022A4F30(u16 a, u16 b, u16 c, u16 d)
{
    Ov16G4F30 *p;
    s32 v;

    if (D_022A5F60[1] != 0) {
        return;
    }
    p = sub_02082320(func_ov16_022A4FB4, 0x12a);
    v = sub_020824b8(p);
    D_022A5F60[1] = v;
    p->f1c = 0;
    p->f20 = 0;
    p->f22 = 1;
    p->f28 = a;
    p->f2c = b;
    p->f24 = c;
    p->f26 = d;
    sub_0202e370(c, d, 100, 0);
}

/* 0x022A4FB4 */
void func_ov16_022A4FB4(void)
{
    Ov16G4FB4 *p;

    p = sub_0208245c();
    switch (p->state) {
    case 0:
        p->f2e = 100;
        p->f2a = p->f2c;
        p->state = 500;
        return;
    case 500:
        p->f2a = p->f2a - 1;
        if (p->f2a >= 0) {
            return;
        }
        if (p->f2e < 0) {
            p->state = 600;
        }
        p->f2e = p->f2e - p->f28;
        p->f2a = p->f2c;
        if (p->f22 & 1) {
            sub_0202e370(p->f24, p->f26, p->f2e, (s16)(100 - p->f2e));
        } else {
            sub_0202e2e8(p->f24, p->f26, p->f2e, (s16)(100 - p->f2e));
        }
        return;
    case 600:
        if (p->f22 & 1) {
            D_022A5F60[1] = 0;
        } else {
            D_022A5F60[2] = 0;
        }
        sub_020823d8(p);
        return;
    }
}

/* 0x022A50AC */
BOOL func_ov16_022A50AC(void)
{
    return D_022A5F60[2] != 0;
}

/* 0x022A50C8 */
BOOL func_ov16_022A50C8(void)
{
    return D_022A5F60[1] != 0;
}

/* 0x022A50E4 */
void func_ov16_022A50E4(void)
{
    Ov16Ctl *p = sub_02082320(func_ov16_022A5120, 0x129);
    s32 v = sub_020824b8(p);
    D_022A5F60[0] = v;
    p->f1c = 0;
    p->f20 = 0;
}

/* Shared tail (ROM has it twice): reset h2a, set f30, six helper calls, state 0x258. */
#define OV16_TAIL(o)                                                       \
    do {                                                                   \
        (o)->f2a = -1;                                                     \
        (o)->f30 = sub_0202a7c4(0, (o)->f2c + 2, func_ov16_022A5844); \
        sub_0202ba14(sub_020502a0((o)->f29, 0), 8, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->f29, 1), 8, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->f29, 2), 0, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->f29, 3), 0, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->f29, 4), 0, (o)->f30);              \
        (o)->f1c = 0x258;                                                  \
    } while (0)
/* 0x022A5120 */
void func_ov16_022A5120(void)
{
    Ov16Ctl *o;

    o = (Ov16Ctl *)sub_0208245c();
    if (o->f20 != 0) {
        o->f20--;
        return;
    }

    switch (o->f1c) {
    case 0:
        sub_0202de40();
        sub_0202de5c();
        sub_0202eb88(0x12);
        sub_0204c19c();
        sub_0204c1b4();
        sub_0203d43c();
        func_ov16_022A5990(o);
        sub_0204edbc(2, -1, 0xf);
        sub_0204edbc(1, -1, 0xf);
        sub_0204edbc(4, -1, 0xf);
        sub_0204edbc(5, -1, 0xf);
        sub_0204ef08(2, -1, 0xf);
        sub_0204ef08(1, -1, 0xf);
        sub_0204ef08(4, -1, 0xf);
        sub_0204ef08(5, -1, 0xf);
        o->f2c = 0;
        func_ov16_022A5A9C(o);
        o->f1c = 0x1f4;
        return;

    case 0x1f4:
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->f1c++;
        return;

    case 0x1f5:
        if (sub_0204cf44() != 0) return;
        OV16_TAIL(o);
        return;

    case 0x258:
        if (o->f2a == -1) return;
        sub_0202b404(o->f30);
        sub_02049d94(1, 1, 1, 0);
        func_ov16_022A4CA0(8, 0, 8, 0x17);
        func_ov16_022A4F30(8, 0, 0x17, 8);
        o->f1c++;
        return;

    case 0x259:
        if (func_ov16_022A50AC() != 0) return;
        if (func_ov16_022A50C8() != 0) return;
        sub_02049d94(0, 1, 2, 3);
        sub_0202e450();
        sub_0202e464();
        func_ov16_022A5DE4(o);
        switch (o->f2a) {
        case 0:
            o->f1c = 0x2bc;
            break;
        case 1:
            o->f1c = 0x320;
            break;
        case 2:
            o->f1c = 0x384;
            break;
        case 0x270f:
            o->f1c = 0x2710;
            break;
        }
        return;

    case 0x2bc:
        sub_0202a610(3);
        sub_0229623c();
        o->f1c++;
        return;

    case 0x2bd:
        if (sub_02296294() != 0) o->f1c = 0x514;
        return;

    case 0x320:
        sub_0202a610(3);
        sub_020603a0();
        {
            Ov16S20 s;
            s.a = 0x7f;
            s.b = 0;
            s.c[0] = 0;
            s.c[1] = 0;
            s.c[2] = 0;
            s.c[3] = 0;
            s.d = 0;
            sub_020e8fec(s.words, 2, 0, 1);
        }
        sub_02285174(0, 4, 0);
        o->f1c++;
        return;

    case 0x321:
        if (sub_020e9320() != 2) return;
        sub_020e92e4();
        o->f1c++;
        return;

    case 0x322:
        if (sub_020e9304() == 0) return;
        sub_02286090();
        sub_020604e8();
        o->f1c = 0x514;
        return;

    case 0x384:
        sub_0202a610(3);
        sub_02292de8(0);
        o->f1c++;
        return;

    case 0x385:
        if (sub_02292e38() != 0) o->f1c = 0x514;
        return;

    case 0x514:
        func_ov16_022A5A9C(o);
        sub_02049d94(1, 1, 1, 0);
        func_ov16_022A4EB0(8, 0, 8, 0x17);
        func_ov16_022A4D20(8, 0, 0x17, 8);
        o->f1c++;
        return;

    case 0x515:
        if (func_ov16_022A50AC() != 0) return;
        if (func_ov16_022A50C8() != 0) return;
        sub_02049d94(0, 1, 2, 3);
        sub_0202e450();
        sub_0202e464();
        OV16_TAIL(o);
        return;

    case 0x2710:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->f1c++;
        return;

    case 0x2711:
        if (sub_0204cf44() != 0) return;
        func_ov16_022A5E10();
        return;

    default:
        return;
    }
}

/* 0x022A5844 */
void func_ov16_022A5844(s32 param_1, s32 param_2)
{
    Ov16Ctl *p;
    s32 flags;
    s16 n;

    p = sub_02082478(D_022A5F60[0]);
    n = p->f2c;
    sub_02080aec();
    flags = sub_02080abc();
    if (sub_0208117c() != 0 && param_1 > 1) {
        sub_0204bfa4(1);
        p->f2a = param_2 - 2;
    }
    if ((flags & 1) || sub_0202bf7c(sub_020502a0(p->f29, 0)) != 0) {
        sub_0204bfa4(1);
        p->f2a = param_2 - 2;
    } else if ((flags & 2) || sub_0202bf7c(sub_020502a0(p->f29, 1)) != 0) {
        sub_0204bfa4(3);
        p->f2a = 9999;
    } else {
        n = param_2 - 2;
    }
    if (n == p->f2c) {
        return;
    }
    if (n == 0) {
        sub_02050368(p->f29, 2, 5);
    } else {
        sub_02050368(p->f29, 2, 4);
    }
    if (n == 1) {
        sub_02050368(p->f29, 3, 3);
    } else {
        sub_02050368(p->f29, 3, 2);
    }
    if (n == 2) {
        sub_02050368(p->f29, 4, 7);
    } else {
        sub_02050368(p->f29, 4, 6);
    }
    p->f2c = n;
}

/* 0x022A5990 */
void func_ov16_022A5990(Ov16Ctl *p)
{
    u8 buf[24];

    sub_0204a3fc(0x80, buf);
    p->f22 = sub_0204b184(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
    p->f23 = sub_0204b20c(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
    p->f24 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    p->f25 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
}

/* 0x022A5A68 */
void func_ov16_022A5A68(Ov16Ctl *p)
{
    sub_0204b934(3, p->f22);
    sub_0204b99c(3, p->f23);
    sub_0204d030(p->f24);
    sub_0204d044(p->f25);
}

/* 0x022A5A9C */
void func_ov16_022A5A9C(Ov16Ctl *self)
{
    Blk64 blk;
    s32 i;
    s32 off;
    s32 j;

    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    self->f26 = sub_0204e8d4(0x97, 0x97 - 0x98, 2);

    *(Blk64 *)&blk = *(Blk64 *)data_022A5EC0;
    ((u8 *)&blk)[12] = self->f26;
    self->f27 = sub_0204f510(&blk);
    sub_02051724(self->f27, 2, 3, 0xB, 0xE, sub_0203d440(0x236C), 0, 2, 0x80);

    *(Blk64 *)&blk = *(Blk64 *)data_022A5EF0;
    ((u8 *)&blk)[12] = self->f26;
    self->f28 = sub_0204f510(&blk);

    sub_0205014c(0xF0, 0x80, 0x60, 0, 0, 0, 1, 5, self->f28, 0);

    i = 0;
    j = 2;
    off = 0;
    do {
        s32 *ptr = (s32 *)sub_020cd158(i);
        if (*ptr != 0) {
            u16 *t = sub_020cd308(ptr);
            sub_02051724(self->f28, 1, j, 0xD, 2, t, off, 2, 0x84);
        }
        i++;
        off += 0x1A;
        j += 2;
    } while (i < 4);

    *(Blk64 *)&blk = *(Blk64 *)data_022A5F20;
    self->f29 = sub_0204f510(&blk);

    sub_0205014c(0x16E, 0x10, 0xC0, 8, 0, 0, 0, 0, self->f29, 1);
    sub_0205014c(0x16F, 0x38, 0xC0, 8, 0, 0, 0, 0, self->f29, 0);
    sub_0205014c(0x256, 0x80, 0x28, 6, 0, 0, 0, 4, self->f29, 2);
    sub_0205014c(0x256, 0x80, 0x48, 6, 0, 0, 0, 2, self->f29, 3);
    sub_0205014c(0x256, 0x80, 0x68, 6, 0, 0, 0, 6, self->f29, 4);

    if (self->f2c == 0) {
        sub_02050368(self->f29, 2, 5);
    }
    if (self->f2c == 1) {
        sub_02050368(self->f29, 3, 3);
    }
    if (self->f2c != 2) {
        return;
    }
    sub_02050368(self->f29, 4, 7);
}

/* 0x022A5DE4 */
void func_ov16_022A5DE4(Ov16Ctl *p)
{
    sub_0204f99c(p->f27);
    sub_0204f99c(p->f28);
    sub_0204f99c(p->f29);
    sub_0204f384(p->f26);
}

/* 0x022A5E10 */
void func_ov16_022A5E10(void)
{
    void *p;

    if (D_022A5F60[0] == 0) {
        return;
    }
    p = sub_02082478(D_022A5F60[0]);
    func_ov16_022A5DE4(p);
    func_ov16_022A5A68(p);
    sub_0203d524();
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0202de40();
    sub_0202de5c();
    sub_020823d8(p);
    D_022A5F60[0] = 0;
}

/* 0x022A5EA0 */
s32 func_ov16_022A5EA0(void)
{
    return D_022A5F60[0] == 0;
}
