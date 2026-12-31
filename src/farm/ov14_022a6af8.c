/* Overlay 14, file 022A6AF8, made from src\ov14\func_<ADDR>.c: 11 functions 0x022A6AF8-0x022A7390.
 * .data 0x022A74CC (0x60 + 0x14 zero bytes), .bss 0x022A7550 (0x10, one word used). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov14.h"

/* The object of this screen's task (0x110 is its priority): every function below reads or writes these fields. */
typedef struct Ov14Obj {
    u8 pad00[0x10];
    void (*f10)(void); /* called when the task ends */
    u8 pad14[8];
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s8 f30;
    u8 f31;
    u8 f32;
    u8 pad33;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
} Ov14Obj;

Ov14Obj *func_ov14_022A6AF8(void);
void func_ov14_022A6C88(Ov14Obj *p);
void func_ov14_022A6E0C(void);
void func_ov14_022A7014(Ov14Obj *p, s32 idx);

/* 6 records of 0x10 bytes, handed to 020CF314 */
u32 g_ov14_022A74CC[24] = {
    0x000C00E5, 0x00000008, 0x00020100, 0x0000FFFF,
    0x0008016E, 0x000100C0, 0x00000100, 0x0000FFFF,
    0x00D00170, 0x000100C0, 0x00010100, 0x0000FFFF,
    0x00780165, 0x00010008, 0x00000100, 0x0000FFFF,
    0x00D80165, 0x00010008, 0x00010100, 0x0000FFFF,
    0x004C00E6, 0x00020070, 0x00050100, 0x0000FFFF,
};

s32 g_ov14_022A7550;

/* 0x022A6AF8 */
Ov14Obj *func_ov14_022A6AF8(void)
{
    if (g_ov14_022A7550 == 0) {
        return 0;
    }
    return sub_02082478(g_ov14_022A7550);
}

/* 0x022A6B1C */
void func_ov14_022A6B1C(s32 a, s32 b)
{
    Ov14Obj *p = sub_02082320(func_ov14_022A6E9C, 0x110);
    p->f10 = func_ov14_022A6E0C;
    p->f24 = 0;
    p->f28 = 0;
    p->f34 = -1;
    p->f1c = a;
    p->f20 = b;
    p->f30 = -1;
    p->f31 = 0xff;
    p->f32 = 0xff;
    p->f2c = 1;
    p->f38 = 0;
    p->f3c = 0;
    p->f40 = -1;
    p->f44 = 0;
    p->f48 = 0;
    p->f4c = 0;
    p->f50 = 0;
    func_ov14_022A6C88(p);
    g_ov14_022A7550 = sub_020824b8(p);
}

/* 0x022A6BB4 */
void func_ov14_022A6BB4(void)
{
    if (g_ov14_022A7550 == 0) {
        return;
    }
    sub_020823e8(g_ov14_022A7550);
}

/* 0x022A6BD4 */
BOOL func_ov14_022A6BD4(void)
{
    return g_ov14_022A7550 == 0;
}

/* 0x022A6BF0 */
s32 func_ov14_022A6BF0(void)
{
    Ov14Obj *p = func_ov14_022A6AF8();
    if (p == 0) {
        return 0;
    }
    return p->f28;
}

/* 0x022A6C08 */
void func_ov14_022A6C08(s32 mode)
{
    Ov14Obj *p = func_ov14_022A6AF8();
    if (p == NULL) {
        return;
    }
    if (mode == 1) {
        p->f2c = 0;
        sub_020cfd94(p->f34, 1);
        sub_020cfd94(p->f34, 2);
        return;
    }
    if (mode != 2) {
        return;
    }
    p->f2c = 1;
    sub_020cfd04(p->f34, 1);
    sub_020cfd04(p->f34, 2);
}

/* 0x022A6C70 */
s32 func_ov14_022A6C70(void)
{
    Ov14Obj *p = func_ov14_022A6AF8();
    if (p == 0) {
        return -1;
    }
    return p->f38;
}

/* 0x022A6C88 */
void func_ov14_022A6C88(Ov14Obj *p)
{
    u8 sp30[0x30];
    u8 sp00[0x30];
    sub_0204ef08(2, -1, 0xf);
    sub_0204ef08(6, -1, 0xe);
    p->f24 = 0;
    p->f38 = 0;
    p->f3c = sub_020cd124();
    p->f30 = sub_0204e95c(0xa0, -1, (s8)p->f1c);
    *(u16 *)(sp30 + 0x00) = 3;
    *(s32 *)(sp30 + 0x04) = 0;
    *(s32 *)(sp30 + 0x08) = 0;
    *(s8 *)(sp30 + 0x0c) = p->f30;
    *(s32 *)(sp30 + 0x10) = 0;
    *(s32 *)(sp30 + 0x14) = 0x16;
    *(s32 *)(sp30 + 0x18) = 0x20;
    *(s32 *)(sp30 + 0x1c) = 4;
    *(u16 *)(sp30 + 0x20) = 0;
    *(u16 *)(sp30 + 0x22) = 0;
    *(u16 *)(sp30 + 0x24) = 0xffff;
    *(u16 *)(sp30 + 0x26) = 0x12;
    *(u16 *)(sp30 + 0x28) = 0xffff;
    *(s32 *)(sp30 + 0x2c) = 0;
    p->f31 = sub_0204f510(sp30);
    *(u16 *)(sp00 + 0x00) = 1;
    *(s32 *)(sp00 + 0x04) = 3;
    *(s32 *)(sp00 + 0x08) = 5;
    *(s8 *)(sp00 + 0x0c) = p->f30;
    *(s32 *)(sp00 + 0x10) = 0;
    *(s32 *)(sp00 + 0x14) = 0x1b;
    *(s32 *)(sp00 + 0x18) = 0x1a;
    *(s32 *)(sp00 + 0x1c) = 0xc;
    *(u16 *)(sp00 + 0x20) = 0;
    *(u16 *)(sp00 + 0x22) = 0;
    *(u16 *)(sp00 + 0x24) = 0x8c;
    *(u16 *)(sp00 + 0x26) = 0xffff;
    *(u16 *)(sp00 + 0x28) = 0xffff;
    *(s32 *)(sp00 + 0x2c) = 0;
    p->f32 = sub_0204f510(sp00);
    p->f34 = sub_020cf314(g_ov14_022A74CC, 6, p->f20, 1);
    if (p->f3c == 1) {
        sub_020cfd94(p->f34, 3);
        sub_020cfd94(p->f34, 4);
    }
    func_ov14_022A7014(p, 0);
}

/* 0x022A6E0C */
void func_ov14_022A6E0C(void)
{
    Ov14Obj *p = sub_0208245c();
    if (p->f34 >= 0) {
        sub_020cf6bc(p->f34);
        p->f34 = -1;
    }
    if (p->f32 != 0xff) {
        sub_0204f99c(p->f32);
        p->f32 = 0xff;
    }
    if (p->f31 != 0xff) {
        sub_0204f99c(p->f31);
        p->f31 = 0xff;
    }
    if (p->f30 >= 0) {
        sub_0204f384(p->f30);
        p->f30 = -1;
    }
    sub_0204f25c(2);
    sub_0204f25c(6);
    g_ov14_022A7550 = 0;
}

/* 0x022A6E9C */
void func_ov14_022A6E9C(void)
{
    Ov14Obj *p = sub_0208245c();
    u32 flags = 0;
    s32 v;
    s32 r3;
    p->f28 = 0;
    if (p->f2c == 0) {
        return;
    }
    v = sub_0208113c();
    if (v != 0) {
        if (sub_0208114c() != 0) {
            s32 a = sub_0208118c();
            s32 b = sub_0208119c();
            s32 c = sub_020cfb40(p->f34, -1, a, b);
            switch (c) {
            case 1:
                flags |= 4;
                break;
            case 2:
                flags |= 8;
                break;
            case 3:
                flags |= 1;
                break;
            case 4:
                flags |= 2;
                break;
            }
        }
    } else {
        v = sub_02080abc();
        if (v & 1) {
            flags |= 8;
        } else {
            v = sub_02080abc();
            if (v & 2) {
                flags |= 4;
            } else {
                v = sub_02080abc();
                if (v & 0x200) {
                    flags |= 1;
                } else {
                    v = sub_02080abc();
                    if (v & 0x100) {
                        flags |= 2;
                    }
                }
            }
        }
    }
    r3 = p->f3c;
    if (r3 == 1) {
        flags &= ~3;
    }
    if (flags & 8) {
        sub_0204bfa4(1);
        p->f28 = 1;
        return;
    }
    if (flags & 4) {
        sub_0204bfa4(3);
        p->f28 = 2;
        return;
    }
    if (flags & 1) {
        p->f38 = (p->f38 + r3 - 1) % r3;
        func_ov14_022A7014(p, p->f38);
        sub_0204bfa4(0xd);
        return;
    }
    if (flags & 2) {
        p->f38 = (p->f38 + r3 + 1) % r3;
        func_ov14_022A7014(p, p->f38);
        sub_0204bfa4(0xd);
    }
}

/* 0x022A7014 */
void func_ov14_022A7014(Ov14Obj *p, s32 idx)
{
    SaveFarm *elem;
    s32 *sb;
    s32 *r8;
    u16 *ret;
    u16 *t8;
    u16 *w;

    if (idx < 0) return;
    if (idx >= 4) return;
    if (p->f40 == idx) return;

    elem = &g_021357C8.farms[idx];
    sb = sub_0204a05c(0x14);
    r8 = sub_0204a05c(0x14);
    sub_0204a05c(0x20);
    p->f40 = idx;
    p->f44 = sub_020cdf4c(elem, g_021357C8.items);
    p->f48 = sub_020ce040(elem, g_021357C8.digimon, sb, r8);
    p->f50 = sub_020ce2e0(elem, g_021357C8.digimon, g_021357C8.items);

    switch (p->f50) {
    case -1:
    default:
        p->f4c = 0;
        idx = 0;
        break;
    case 0:
        p->f4c = 0x1e;
        idx = 4;
        break;
    case 1:
        p->f4c = 0x14;
        idx = 3;
        break;
    case 2:
        p->f4c = 0xa;
        idx = 2;
        break;
    case 3:
        p->f4c = 0;
        idx = 5;
        break;
    case 4:
        p->f4c = -10;
        idx = 1;
        break;
    case 5:
        p->f4c = -20;
        idx = 0;
        break;
    }

    sub_0204fe74(p->f32, -1, -1, -1, -1, 0xFFFF);
    sub_0204ff40(p->f32);
    ret = sub_020cd308(elem);
    sub_02051a04(p->f31, 0x12, 1, 9, 2, ret, 0, (u8)p->f1c, 3, 2, 4);

    ret = sub_0203deb4(0x193);
    sub_02051724(p->f32, 2, 1, 0x10, 2, ret, 0, 2, 0x88);
    ret = sub_0203deb4(0x194);
    sub_02051724(p->f32, 2, 3, 0x10, 2, ret, 0x20, 2, 0x88);
    sub_0203dbac(0, p->f44, 4);
    ret = sub_0203deb4(0xf5);
    sub_02051724(p->f32, 0x13, 1, 5, 2, ret, 0x40, 2, 0x8a);
    sub_0203dbac(0, p->f48, 4);
    ret = sub_0203deb4(0xf5);
    sub_02051724(p->f32, 0x13, 3, 5, 2, ret, 0x4a, 2, 0x8a);

    if (p->f50 < 0) {
        sub_020cfec4(p->f34, 5, 0x3e7, 0);
        return;
    }
    sub_020cfec4(p->f34, 5, 0x70, 0);
    sub_020cfc44(p->f34, 5, idx, -1);

    t8 = sub_0204a05c(8);
    w = (u16 *)sub_0203da18(p->f4c, t8, 7);
    w[0] = 0xc;
    w[1] = 0xffff;
    sub_02051724(p->f32, 0xd, 9, 0xe, 4, t8, 0x54, 6, 6);
}
