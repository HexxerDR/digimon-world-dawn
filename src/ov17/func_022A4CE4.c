#include "types.h"
#include "ov17_big_ov17.h"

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
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5c;
    s32 f60;
    s16 *f64;
} Ov17Mid;

typedef struct { s16 v[4]; } E8;

extern E8 D_022A7C8C[][3];
extern u8 D_022A5918[];

s32 sub_022a65fc(void);
void sub_0204a3fc(s32, void *);
void sub_0204e848(s32, s32);
void sub_0202eb88(s32);
void sub_0207ac0c(void);
void sub_0207ac30(void);
void sub_0202de40(void);
void sub_0202de5c(void);
void sub_0204c19c(void);
void sub_0204c1b4(void);
s32 sub_0204b20c(void *, s8, u16, s8, s32, s32, s32, s32, s32, s32);
void sub_022a55d8(s32);
void sub_0204cd00(s32, s32, u16, s16, s16);
void sub_0204cd5c(s32, s32, u16, s16, s16);
void sub_0204cdb4(s32, s32, u16, s16, s16);
void sub_022a6210(s32, u16, s32, s32, s32);
s32 sub_02030c64(s32);
s32 sub_02032b4c(void);
void sub_02033000(s32);
void SetDigimonLevel(void *, s32);
void sub_02058898(s32, s32, s32, void *);
void sub_020588f8(s32);
void sub_02058854(void);
void sub_020588d4(s32, s32);
void sub_020586dc(void);
s32 sub_02058700(void);
s16 sub_020502a0(s32, s32);
void sub_0202ba14(s16, s32, s32);
s32 sub_0202d068(u16, s32, s32, s32, s32, s32, s32);
s32 sub_0204cf78(s32);
s32 sub_0204cf8c(s32);
void sub_0203e8ec(s32, s16);
void sub_022a616c(void);
void sub_022a5aec(void);
void sub_0203e548(void);
void sub_022a5b88(void);
void sub_0202b404(s32);

void func_ov17_022A4CE4(void)
{
    Ov17Mid *p;
    s32 r;
    s32 a;
    s32 b;
    s32 c;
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
        sub_022a5b88();
        p->f1c = p->f1c + 1;
        return;

    case 1:
        if (sub_022a65fc() != 0x1f4) {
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
        sub_022a55d8(0);
        p->h24 = 0;
        p->h40 = -1;
        p->f44 = 0x18;
        p->f48 = p->f3c * 16 + 0x38;
        p->f5c = sub_0202a7c4(0, p->f3c, D_022A5918);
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
            sub_022a55d8(1);
            p->f1c = 0x320;
            return;
        case -1:
        default:
            break;
        }
        break;

    case 0x2bc:
        if (sub_022a65fc() != 0x1f4) {
            return;
        }
        sub_022a55d8(1);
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
        if (sub_022a65fc() != 0x1f4) {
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
        sub_022a6210(p->h40, 2, p->f50, p->f54, p->f58);
        sub_02030c64(p->f64[4]);
        o = (u8 *)sub_02032b4c();
        sub_02033000(*(s32 *)o);
        SetDigimonLevel(o, p->f64[5]);
        sub_02058898(1, 1, 8, o + 8);
        sub_020588f8(*(s32 *)o);
        sub_02058854();
        sub_020588d4(5, 4);
        sub_020586dc();
        p->f54 = (s32)(o + 8);
        p->f1c = p->f1c + 1;
        return;

    case 0x385:
        if (sub_02058700() != 1) {
            return;
        }
        sub_022a6210(p->h40, 1, p->f50, p->f54, p->f58);
        sub_02030c64(p->f64[0]);
        o = (u8 *)sub_02032b4c();
        sub_02033000(*(s32 *)o);
        SetDigimonLevel(o, p->f64[1]);
        sub_02058898(1, 1, 8, o + 8);
        sub_020588f8(*(s32 *)o);
        sub_02058854();
        sub_020588d4(5, 4);
        sub_020586dc();
        p->f50 = (s32)(o + 8);
        p->f1c = p->f1c + 1;
        return;

    case 0x386:
        if (sub_02058700() != 1) {
            return;
        }
        sub_022a6210(p->h40, 4, p->f50, p->f54, p->f58);
        sub_02030c64(p->f64[8]);
        o = (u8 *)sub_02032b4c();
        sub_02033000(*(s32 *)o);
        SetDigimonLevel(o, p->f64[9]);
        sub_02058898(1, 1, 8, o + 8);
        sub_020588f8(*(s32 *)o);
        sub_02058854();
        sub_020588d4(5, 4);
        sub_020586dc();
        p->f58 = (s32)(o + 8);
        p->f1c = p->f1c + 1;
        return;

    case 0x387:
        if (sub_02058700() != 1) {
            return;
        }
        sub_022a6210(p->h40, 7, p->f50, p->f54, p->f58);
        p->h20 = 0x3c;
        p->f1c = 0x2710;
        return;

    case 0x2710:
        if (sub_022a65fc() != 0x1f4) {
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
        sub_022a616c();
        sub_022a5aec();
        sub_0203e548();
        return;

    default:
        return;
    }
}
