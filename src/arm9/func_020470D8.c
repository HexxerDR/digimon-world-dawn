#include "types.h"
#include "arm9_ca.h"

extern void func_02047180(void);
extern u8 g_arm9_0214AFF8[];

void func_arm9_020470D8(u8 *p)
{
    s32 k;
    u8 *o;

    k = func_arm9_02049800((s32)p);
    if (*(s8 *)(g_arm9_0214AFF8 + 6) == -1) {
        return;
    }
    o = sub_02082320((char *)func_02047180, 0x107);
    if (k == 0) {
        *(s32 *)(o + 0x1c) = 0x1f4;
    }
    if (k == 1) {
        *(s32 *)(o + 0x1c) = 0x258;
    }
    if (k == 2) {
        *(s32 *)(o + 0x1c) = 0x2bc;
    }
    if (k == 3) {
        *(s32 *)(o + 0x1c) = 0x320;
    }
    o[0x68] = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    sub_0204c1e4();
    sub_0204c214();
    func_arm9_0203EC50(p);
}

