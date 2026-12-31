/* Overlay 14, file 022A4CA0, made from src\ov14\func_<ADDR>.c: 6 functions 0x022A4CA0-0x022A527C.
 * .data 0x022A73C0 (4), .bss 0x022A7540 (4). */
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
#include "shared/ov06.h"
#include "shared/ov14.h"

/* The 0x14 bytes that 022A4F78 builds for 020E8FEC: it fills h8..hE with halfword stores, the callee takes five
   words (shared Words5). One object, both views, as Ov16S20 in merged\ov16. */
typedef union {
    struct {
        s32 w0;
        s32 w4;
        u16 h8, hA, hC, hE;
        s32 w10;
    };
    Words5 words;
} Ov14S20;

void func_ov14_022A4D4C(u8 *p);
void func_ov14_022A4EE8(void);
void func_ov14_022A51FC(u8 *p);

s32 g_ov14_022A73C0 = -1;
s32 g_ov14_022A7540;
/* 0x022A4CA0 */
void func_ov14_022A4CA0(void *digimon)
{
    u8 *p = (u8 *)sub_02082320(func_ov14_022A4F78, 0x110);
    *(void **)(p + 0x10) = (void *)func_ov14_022A4EE8;
    *(s32 *)(p + 0x1c) = 0;
    *(void **)(p + 0x20) = digimon;
    if (digimon == 0) {
        *(void **)(p + 0x20) = g_021357C8.digimon;
    }
    *(s32 *)(p + 0x28) = -1;
    *(s32 *)(p + 0x24) = 0;
    p[0x2c] = 0xff;
    g_ov14_022A73C0 = -1;
    func_ov14_022A4D4C(p);
    g_ov14_022A7540 = sub_020824b8(p);
}

/* 0x022A4D28 */
s32 func_ov14_022A4D28(void)
{
    if (g_ov14_022A7540 == 0) {
        return g_ov14_022A73C0;
    }
    return -1;
}

/* 0x022A4D4C */
void func_ov14_022A4D4C(u8 *p)
{
    u8 sp14[0x30];
    u16 *t;
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x28) = -1;
    *(s32 *)(p + 0x24) = 0;
    sub_0204edbc(2, -1, 0xf);
    sub_0204edbc(1, -1, 0xe);
    sub_0204edbc(4, -1, 0xd);
    sub_0204edbc(5, -1, 0xc);
    sub_0204ef08(2, -1, 0xf);
    sub_0204ef08(1, -1, 0xe);
    sub_0204ef08(4, -1, 0xd);
    sub_0204ef08(5, -1, 0xc);
    *(s32 *)(p + 0x28) = sub_0207a944(0x1e4, 0x80, -0x38, 0xf, 0);
    sub_0207d320(*(s32 *)(p + 0x28), 1);
    sub_0207d260(*(s32 *)(p + 0x28), 3);
    sub_0202e268(0, 0x28);
    *(u16 *)(sp14 + 0x00) = 4;
    *(s32 *)(sp14 + 0x04) = 0;
    *(s32 *)(sp14 + 0x08) = 3;
    *(s8 *)(sp14 + 0x0c) = 0;
    *(s32 *)(sp14 + 0x10) = 0;
    *(s32 *)(sp14 + 0x14) = 0;
    *(s32 *)(sp14 + 0x18) = 0x1f;
    *(s32 *)(sp14 + 0x1c) = 2;
    *(u16 *)(sp14 + 0x20) = 0;
    *(u16 *)(sp14 + 0x22) = 0;
    *(u16 *)(sp14 + 0x24) = 0x3e;
    *(u16 *)(sp14 + 0x26) = 0xffff;
    *(u16 *)(sp14 + 0x28) = 0xffff;
    *(s32 *)(sp14 + 0x2c) = 0;
    p[0x2c] = sub_0204f510(sp14);
    sub_0203d390(0);
    t = sub_0203d40c(0x39);
    sub_02051724(p[0x2c], 0, 0, 0x1f, 2, t, 0, 2, 0x88);
    sub_0203d3dc();
    *(s32 *)(p + 0x24) = 0;
    func_ov14_022A51FC(p);
}

/* 0x022A4EE8 */
void func_ov14_022A4EE8(void)
{
    u8 *p = (u8 *)sub_0208245c();
    if (p[0x2c] != 0xff) {
        sub_0204f99c(p[0x2c]);
        p[0x2c] = 0xff;
    }
    if (*(s32 *)(p + 0x28) >= 0) {
        sub_0207ac54(*(s32 *)(p + 0x28));
        *(s32 *)(p + 0x28) = -1;
    }
    sub_0204f25c(5);
    sub_0204f25c(4);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f208(5);
    sub_0204f208(4);
    sub_0204f208(1);
    sub_0204f208(2);
    g_ov14_022A7540 = 0;
}

/* 0x022A4F78 */
void func_ov14_022A4F78(void)
{
    u8 *p = (u8 *)sub_0208245c();
    Ov14S20 s;
    s32 *q;
    s32 r;
    switch (*(s32 *)(p + 0x1c)) {
    case 0:
        sub_020d2ee8(8, 0, 0);
        func_ov06_022861D4(0, 7, 0, 0, *(s32 *)(p + 0x20));
        s.w0 = 0x7f;
        s.w4 = 0;
        s.h8 = 0;
        s.hA = 0;
        s.hC = 0;
        s.hE = 0;
        s.w10 = 0;
        sub_020e8fec(s.words, 7, 0, 0x20);
        sub_020e9330(1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0xa;
        break;
    case 0xa:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020e9330(2);
        *(s32 *)(p + 0x1c) = 0x14;
        break;
    case 0x14:
        q = sub_020e9400();
        if (q == 0) {
            func_ov06_02286834(0);
            *(s32 *)(p + 0x24) = 0;
        } else {
            func_ov06_02286834(*q);
            *(s32 *)(p + 0x24) = *q;
        }
        func_ov14_022A51FC(p);
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        if (r == 1) {
            g_ov14_022A73C0 = 1;
        } else if (r == 2) {
            g_ov14_022A73C0 = 0;
        }
        sub_020e9330(1);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0x1e;
        break;
    case 0x1e:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_ov06_022867B8();
        sub_020e92e4();
        sub_020d2f58();
        *(s32 *)(p + 0x1c) = 0x28;
        break;
    case 0x28:
        if (sub_020e9304() == 0) {
            return;
        }
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_020823d8(sub_0208245c());
        break;
    }
}

/* 0x022A51FC */
void func_ov14_022A51FC(u8 *p)
{
    s32 iVar1 = sub_02034604(*(s32 *)(p + 0x24));
    s32 iVar2 = *(s32 *)(p + 0x28);
    if (iVar1 == 0) {
        if (iVar2 >= 0) {
            sub_0207c1b4(iVar2, 0x10);
        }
        if (p[0x2c] == 0xff) {
            return;
        }
        sub_0204fbf8(p[0x2c], 0, 0x3e7);
        return;
    }
    if (iVar2 >= 0) {
        sub_0207c284(iVar2, 0x10);
        sub_0207d47c(*(s32 *)(p + 0x28));
    }
    if (p[0x2c] == 0xff) {
        return;
    }
    sub_0204fbf8(p[0x2c], 0, 3);
}
