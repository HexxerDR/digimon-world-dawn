#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_0204882C[];

void func_arm9_020485A8(u8 *p)
{
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);
    u8 *q = sub_02082320(g_arm9_0204882C, 0x127);

    if (a == 0) {
        *(s32 *)(q + 0x1c) = 500;
    }
    if (a == 1) {
        *(s32 *)(q + 0x1c) = 600;
    }
    if (a == 2) {
        *(s32 *)(q + 0x1c) = 700;
    }
    if (a == 3) {
        *(s32 *)(q + 0x1c) = 800;
    }
    if (a == 9) {
        *(s32 *)(q + 0x1c) = 0x514;
    }
    *(u16 *)(q + 0x6c) = b;
    *(u16 *)(q + 0x6e) = *(u16 *)(p + b * 2 + 0x70);
    *(u16 *)(q + 0x70) = *(s8 *)(p + b + 0x78);
    *(u16 *)(q + 0x72) = *(s8 *)(p + b + 0x7c);
    q[0x68] = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}

