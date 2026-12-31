#include "types.h"
#include "arm9_d.h"

extern void sub_020da2f8();
extern void sub_020da294(s32);
extern s32 sub_020db08c(void);
extern s32 sub_020da278(s32);
extern u8 g_021F81E0[];
extern u8 g_arm9_0212F630[];
extern u8 g_arm9_0212F644[];
extern u8 g_arm9_0212F664[];
extern u8 g_arm9_0212F680[];

void func_arm9_020DAF24(u8 *p)
{
    s32 s;
    s32 r;
    void (*cb)(void *);
    void (*cb2)(void *, s32, s32);

    if (*(u16 *)(p + 2) != 0) {
        sub_020da2f8();
        s = *(u16 *)(p + 2);
        if (s == 0xc) {
            sub_020da294(9);
            return;
        }
        if (s == 0xb) {
            sub_020da294(9);
            return;
        }
        if (s == 1) {
            sub_020da294(8);
            return;
        }
        sub_020da294(9);
        return;
    }
    s = *(u16 *)(p + 8);
    if (s == 8) {
        return;
    }
    if (s == 7) {
        cb = *(void (**)(void *))(g_021F81E0 + 0x18);
        if (cb != 0) {
            cb(g_arm9_0212F630);
        }
        sub_020da294(4);
        r = sub_020db08c();
        if (r == 0) {
            cb = *(void (**)(void *))(g_021F81E0 + 0x18);
            if (cb != 0) {
                cb(g_arm9_0212F644);
            }
            sub_020da294(3);
            return;
        }
        *(u16 *)(g_021F81E0 + 0xa) = *(u16 *)(p + 0xa);
        return;
    }
    if (s == 6) {
        return;
    }
    if (s == 9) {
        cb = *(void (**)(void *))(g_021F81E0 + 0x18);
        if (cb != 0) {
            cb(g_arm9_0212F664);
        }
        sub_020da2f8(0x14);
        sub_020da294(9);
        return;
    }
    if (s == 0x1a) {
        return;
    }
    if (*(s32 *)(g_021F81E0 + 0x18) != 0) {
        r = sub_020da278(s);
        cb2 = *(void (**)(void *, s32, s32))(g_021F81E0 + 0x18);
        cb2(g_arm9_0212F680, *(u16 *)(p + 8), r);
    }
    sub_020da294(9);
}
