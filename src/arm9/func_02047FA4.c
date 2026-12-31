#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0204810C[];

void func_arm9_02047FA4(u8 *p)
{
    s32 r5 = (s32)p;
    s32 r6 = func_arm9_02049800(r5);
    s32 r4 = func_arm9_02049800(r5);
    u8 *q = sub_02082320((char *)g_arm9_0204810C, 0x127);
    s32 r1, r2;
    r2 = r5 + r4;
    if (r6 == 0) {
        r1 = 0x1f4;
        *(s32 *)(q + 0x1c) = r1;
    }
    if (r6 == 1) {
        r1 = 0x258;
        *(s32 *)(q + 0x1c) = r1;
    }
    if (r6 == 2) {
        r1 = 0x2bc;
        *(s32 *)(q + 0x1c) = r1;
    }
    if (r6 == 3) {
        r1 = 0x320;
        *(s32 *)(q + 0x1c) = r1;
    }
    if (r6 == 9) {
        r1 = 0x514;
        *(s32 *)(q + 0x1c) = r1;
    }
    *(s16 *)(q + 0x6c) = (s16)r4;
    *(s16 *)(q + 0x6e) = *(u16 *)(r5 + r4 * 2 + 0x70);
    *(s16 *)(q + 0x70) = (s16)*(s8 *)(r2 + 0x78);
    *(s16 *)(q + 0x72) = (s16)*(s8 *)(r2 + 0x7c);
    r1 = *(u16 *)(r5 + 2);
    *(u8 *)(q + 0x68) = (u8)r1;
    sub_0203e950(*(u16 *)(r5 + 2) & 0xff);
    func_arm9_0203EC50((void *)r5);
}
