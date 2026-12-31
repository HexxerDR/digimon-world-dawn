#include "types.h"

typedef struct Blk2029E30 {
    u32 w[4];
} Blk2029E30;

typedef struct G2029E30 {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad0c[8];
    s32 (*f14)(u32, u32 *, u32);
    u8 pad18[4];
    u32 *f1c;
    u32 f20;
    s32 f24;
    s32 f28;
    u32 f2c[2];
    u32 f34;
    u32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    u8 pad48[4];
    s32 f4c;
    s32 f50;
    u8 md5[0x58];       /* 0x54: MD5 context */
    Blk2029E30 digest;  /* 0xac */
} G2029E30;

/* only used by 0x0202981C-0x0202A38C: static of that source file */
static G2029E30 g_arm9_02134984 = { 0 };

void sub_0202a2d4(void);
s32 sub_0202a2fc(void);
void sub_02029ddc(void);
void sub_0200bdd8(u8 *);
void sub_0200bce4(u8 *, u32 *, s32);
void sub_0200bc20(u32 *, u8 *);
void sub_0200748c(u32 *, s32, s32);
s32 sub_02029da4(void);

void func_arm9_02029E30(void)
{
    switch (g_arm9_02134984.f4c) {
    case 2:
        if (g_arm9_02134984.f38 != -1) {
            g_arm9_02134984.f4c = 5;
            break;
        }
        sub_0202a2d4();
        break;
    case 3:
        if (g_arm9_02134984.f8 == 0) {
            s32 i;
            s32 flag;
            u32 *p;
            s32 r0;
            p = g_arm9_02134984.f1c;
            flag = 1;
            for (i = 0; i < 2; i++) {
                if (p[4 + i] != g_arm9_02134984.f2c[i]) {
                    flag = 0;
                    break;
                }
            }
            if (flag != 0) {
                if (g_arm9_02134984.f44 < (s32)p[6]) {
                    g_arm9_02134984.f40 = g_arm9_02134984.f3c - 1;
                    g_arm9_02134984.f44 = p[6];
                }
            }
            r0 = sub_0202a2fc();
            switch (r0) {
            case -1:
                g_arm9_02134984.f0 = -1;
                g_arm9_02134984.f4 = 9;
                break;
            case 0:
                if (g_arm9_02134984.f40 > -1) {
                    g_arm9_02134984.f4c = 2;
                    g_arm9_02134984.f38 = g_arm9_02134984.f44;
                } else {
                    g_arm9_02134984.f0 = -1;
                    g_arm9_02134984.f4 = 6;
                }
                break;
            case 1:
                break;
            }
        } else {
            sub_02029ddc();
        }
        break;
    case 5: {
        u32 r4;
        u32 block;
        s32 r0;
        r4 = g_arm9_02134984.f20;
        block = g_arm9_02134984.f38 % g_arm9_02134984.f34;
        r0 = g_arm9_02134984.f14(block * r4, g_arm9_02134984.f1c, r4);
        g_arm9_02134984.f4 = r0;
        if (r0 != 0) {
            g_arm9_02134984.f0 = -1;
            g_arm9_02134984.f4c = 0;
        } else {
            g_arm9_02134984.f4c = 1;
            g_arm9_02134984.f50 = 6;
        }
        break;
    }
    case 6:
        if (g_arm9_02134984.f8 == 0) {
            u32 *p;
            s32 flag;
            s32 i;
            p = g_arm9_02134984.f1c;
            g_arm9_02134984.digest = *(Blk2029E30 *)p;
            flag = 0;
            for (i = 0; i < 4; i++) {
                p[i] = 0;
            }
            sub_0200bdd8(g_arm9_02134984.md5);
            sub_0200bce4(g_arm9_02134984.md5, g_arm9_02134984.f1c, g_arm9_02134984.f28);
            sub_0200bc20(p, g_arm9_02134984.md5);
            for (i = 0; i < 4; i++) {
                if (p[i] != g_arm9_02134984.digest.w[i]) {
                    flag = 1;
                    break;
                }
            }
            if (flag != 0) {
                g_arm9_02134984.f0 = -1;
                g_arm9_02134984.f4 = 7;
            } else {
                sub_0200748c(g_arm9_02134984.f1c, g_arm9_02134984.f24, g_arm9_02134984.f28);
                g_arm9_02134984.f0 = 2;
                g_arm9_02134984.f4 = 0;
            }
        } else {
            sub_02029ddc();
        }
        g_arm9_02134984.f4c = 0;
        g_arm9_02134984.f50 = 0;
        g_arm9_02134984.f24 = 0;
        g_arm9_02134984.f28 = 0;
        break;
    case 1:
        if (sub_02029da4() != 0) {
            g_arm9_02134984.f4c = g_arm9_02134984.f50;
        }
        break;
    default:
        break;
    }
}

