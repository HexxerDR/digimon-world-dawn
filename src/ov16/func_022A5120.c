#include "types.h"

typedef struct Ov16Ctl {
    u8 pad00[0x1c];
    s32 f1c;
    u16 h20;
    u8 pad22[7];
    u8 b29;
    s16 h2a;
    s16 h2c;
    u8 pad2e[2];
    s32 f30;
} Ov16Ctl;

extern s8 data_022A5844[];

typedef struct Ov16S20 {
    s32 a;
    s32 b;
    u16 c[4];
    s32 d;
} Ov16S20;

void *sub_0208245c(void);
void sub_0202de40(void);
void sub_0202de5c(void);
void sub_0202eb88(s32);
void sub_0204c19c(void);
void sub_0204c1b4(void);
void sub_0203d43c(void);
void sub_022a5990(void *);
void sub_0204edbc(s32, s32, s8);
void sub_0204ef08(s32, s32, s32);
void sub_022a5a9c(void *);
void sub_0202e000(s32, s32, s32);
void sub_0202e088(s32, s32, s32);
s32 sub_0204cf44(void);
s32 sub_0202a7c4(s32, s32, s32);
void sub_0202b404(s32);
u16 sub_020502a0(u8, s8);
void sub_0202ba14(s32, s32, s32);
void sub_02049d94(s32, s32, s32, s32);
void sub_022a4ca0(s32, s32, s32, s32);
void sub_022a4f30(s32, s32, s32, s32);
s32 sub_022a50ac(void);
s32 sub_022a50c8(void);
void sub_0202e450(void);
void sub_0202e464(void);
void func_ov16_022A5DE4(void *);
void sub_0202a610(s32);
void sub_0229623c(void);
s32 sub_02296294(void);
void sub_020603a0(void);
void sub_020e8fec(Ov16S20 s, s32, s32, s32);
void sub_02285174(s32, s32, s32);
s32 sub_020e9320(void);
void sub_020e92e4(void);
s32 sub_020e9304(void);
void sub_02286090(void);
void sub_020604e8(void);
void sub_02292de8(s32);
s32 sub_02292e38(void);
void sub_022a4eb0(s32, s32, s32, s32);
void sub_022a4d20(s32, s32, s32, s32);
void sub_0202e110(u16, s32, s32);
void sub_0202e1bc(u16, s32, s32);
void sub_022a5e10(void);

/* Shared tail (ROM has it twice): reset h2a, set f30, six helper calls, state 0x258. */
#define OV16_TAIL(o)                                                       \
    do {                                                                   \
        (o)->h2a = -1;                                                     \
        (o)->f30 = sub_0202a7c4(0, (o)->h2c + 2, (s32)data_022A5844);     \
        sub_0202ba14(sub_020502a0((o)->b29, 0), 8, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->b29, 1), 8, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->b29, 2), 0, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->b29, 3), 0, (o)->f30);              \
        sub_0202ba14(sub_020502a0((o)->b29, 4), 0, (o)->f30);              \
        (o)->f1c = 0x258;                                                  \
    } while (0)

void func_ov16_022A5120(void)
{
    Ov16Ctl *o;

    o = (Ov16Ctl *)sub_0208245c();
    if (o->h20 != 0) {
        o->h20--;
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
        sub_022a5990(o);
        sub_0204edbc(2, -1, 0xf);
        sub_0204edbc(1, -1, 0xf);
        sub_0204edbc(4, -1, 0xf);
        sub_0204edbc(5, -1, 0xf);
        sub_0204ef08(2, -1, 0xf);
        sub_0204ef08(1, -1, 0xf);
        sub_0204ef08(4, -1, 0xf);
        sub_0204ef08(5, -1, 0xf);
        o->h2c = 0;
        sub_022a5a9c(o);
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
        if (o->h2a == -1) return;
        sub_0202b404(o->f30);
        sub_02049d94(1, 1, 1, 0);
        sub_022a4ca0(8, 0, 8, 0x17);
        sub_022a4f30(8, 0, 0x17, 8);
        o->f1c++;
        return;

    case 0x259:
        if (sub_022a50ac() != 0) return;
        if (sub_022a50c8() != 0) return;
        sub_02049d94(0, 1, 2, 3);
        sub_0202e450();
        sub_0202e464();
        func_ov16_022A5DE4(o);
        switch (o->h2a) {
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
            sub_020e8fec(s, 2, 0, 1);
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
        sub_022a5a9c(o);
        sub_02049d94(1, 1, 1, 0);
        sub_022a4eb0(8, 0, 8, 0x17);
        sub_022a4d20(8, 0, 0x17, 8);
        o->f1c++;
        return;

    case 0x515:
        if (sub_022a50ac() != 0) return;
        if (sub_022a50c8() != 0) return;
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
        sub_022a5e10();
        return;

    default:
        return;
    }
}

