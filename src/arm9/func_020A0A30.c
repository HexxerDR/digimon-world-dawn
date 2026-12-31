#include "types.h"

typedef struct Hc5S {
    u8 pad0[0xd];
    u8 b0d;
    u8 pad1[7];
    u8 b15;
    u8 pad2[4];
    u16 h1a;
    s32 w1c;
    u8 pad3[0xe8 - 0x20];
    s32 e8;
    u32 ec;
    u32 f0;
    s32 f4;
    u8 pad4[0x1a0 - 0xf8];
    s32 w1a0;
    u8 pad5[0x1b4 - 0x1a4];
    u16 h1b4;
    u8 pad6[2];
    s32 w1b8;
    u8 pad7[0x204 - 0x1bc];
    s32 w204;
} Hc5S;

extern u8 g_arm9_0212A938[];

void sub_020a0a2c(s32);
s32 sub_020ad264(s32);
s32 sub_020ad274(s32, s32);
s32 sub_020a16e4(s32);
void sub_020ad2d0(s32, s32);
Hc5S *sub_0209FE30(void);
s32 sub_020acf88(s32);
s32 sub_020acf64(s32);
void sub_0209FE1C(s32);
void sub_020a55e8(s32);
s32 sub_020a1034(void);
unsigned long long sub_02006490(void);
s32 sub_020a082c(s32);
void sub_020a06b4(void);
void sub_020a37c4(s32, s32);
s32 sub_020a3978(void);
s32 sub_020acfcc(s32, u8 *, s32);
void sub_020a2fb0(void);
void sub_020a337c(s32);
void sub_020a34bc(s32, s32, s32);
void sub_020a5290(s32, s32, s32);
s32 sub_020a0ef0(void);

void func_arm9_020A0A30(s32 a, s32 b, s32 c)
{
    s32 i;
    s32 x;
    s32 r4;
    Hc5S *p;
    Hc5S *q;
    unsigned long long t;

    switch (b) {
    case 0:
        sub_020a0a2c(c);
        return;
    case 4:
        i = 0;
        if (sub_020ad264(a) > 0) {
            do {
                x = sub_020ad274(a, i);
                if (sub_020a16e4(x) == 0) {
                    sub_020ad2d0(a, x);
                    i--;
                }
                i++;
            } while (i < sub_020ad264(a));
        }
        switch (sub_0209FE30()->w1a0) {
        case 2:
            i = 0;
            if (sub_020ad264(a) > 0) {
                do {
                    x = sub_020ad274(a, i);
                    if (sub_0209FE30()->w1c != 0) {
                        p = sub_0209FE30();
                        if (p->w1c == sub_020acf88(x)) {
                            if (sub_0209FE30()->h1a != 0) {
                                p = sub_0209FE30();
                                if (p->h1a == sub_020acf64(x)) {
                                    break;
                                }
                            }
                        }
                    }
                    i++;
                } while (i < sub_020ad264(a));
            }
            if (i < sub_020ad264(a)) {
                sub_0209FE1C(3);
                sub_0209FE30()->w204 = 0;
                sub_020a55e8(sub_0209FE30()->w204);
                if (sub_020a1034() != 0) {
                    return;
                }
                return;
            }
            sub_0209FE30()->e8 = 2;
            p = sub_0209FE30();
            t = sub_02006490();
            p->ec = (u32)t;
            p->f0 = (u32)(t >> 32);
            return;
        case 3:
            sub_020a082c(1);
            sub_020a06b4();
            if (sub_020ad264(a) != 0) {
                sub_020a37c4(0, 0);
                if (sub_020a3978() != 0) {
                    return;
                }
                sub_0209FE1C(4);
                sub_0209FE30()->e8 = 0;
                return;
            }
            sub_0209FE30()->e8 = 2;
            p = sub_0209FE30();
            t = sub_02006490();
            p->ec = (u32)t;
            p->f0 = (u32)(t >> 32);
            return;
        case 5:
            if (sub_020ad264(a) != 0) {
                do {
                    x = sub_020ad274(a, 0);
                    if (sub_020acf88(x) == sub_0209FE30()->w1b8) {
                        if (sub_020acf64(x) == sub_0209FE30()->h1b4) {
                            break;
                        }
                    }
                    sub_020ad2d0(a, x);
                } while (sub_020ad264(a) != 0);
            }
            if (sub_020ad264(a) != 0) {
                r4 = sub_020acfcc(sub_020ad274(a, 0), g_arm9_0212A938, 0);
                if (sub_0209FE30()->b15 == 1 && r4 == sub_0209FE30()->f4) {
                    if (sub_020a082c(0) != 0) {
                        if (sub_0209FE30()->b0d != 0) {
                            sub_020a2fb0();
                            if (sub_020a3978() != 0) {
                                return;
                            }
                        }
                    } else {
                        sub_020a337c(sub_0209FE30()->f4);
                        if (sub_020a3978() != 0) {
                            return;
                        }
                        sub_0209FE1C(4);
                        p = sub_0209FE30();
                        sub_020a34bc(0, 0, p->f4);
                        if (sub_020a3978() != 0) {
                            return;
                        }
                        return;
                    }
                }
                sub_0209FE1C(6);
                sub_020a5290(0, 0, sub_020ad274(a, 0));
                if (sub_020a0ef0() != 0) {
                    return;
                }
                return;
            }
            sub_0209FE30()->e8 = 2;
            p = sub_0209FE30();
            t = sub_02006490();
            p->ec = (u32)t;
            p->f0 = (u32)(t >> 32);
            return;
        }
        return;
    case 5:
        break;
    }
    return;
}
