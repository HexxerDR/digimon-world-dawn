#include "types.h"

extern void sub_02019AD4(void *, void *, s32, s32);
extern void sub_020C1470(void *);
extern u8 g_arm9_0212CCE0[];
extern u8 data_0212CCD0[];

s32 func_arm9_020BE448(u8 *s, u32 a, u32 b, u32 c) {
    u8 *ip;

    if (s == NULL) {
        sub_02019AD4(g_arm9_0212CCE0, data_0212CCD0, 0, 0x94);
    }
    if (s == NULL) {
        return 1;
    }
    if (*(u32 *)(s + 0x2c) == 0) {
        return 1;
    }
    if (b == 0 || a == 0) {
        a = 0;
        b = 0;
    }
    *(u32 *)(s + 0x24) = *(u32 *)(s + 0x24) + 1;
    ip = *(u8 **)(s + 8);
    *(u32 *)(ip + 0x1c) = *(u32 *)(ip + 0x1c) + 1;
    ((void (*)(u8 *, u32, u32, u32))*(u32 *)(s + 0x2c))(s, a, b, c);
    *(u32 *)(s + 0x24) = *(u32 *)(s + 0x24) - 1;
    ip = *(u8 **)(s + 8);
    *(u32 *)(ip + 0x1c) = *(u32 *)(ip + 0x1c) - 1;
    ip = *(u8 **)(s + 8);
    if (*(u32 *)(ip + 0x14) != 0 && *(u32 *)(ip + 0x1c) == 0) {
        sub_020C1470(ip);
        return 0;
    }
    return 1;
}
