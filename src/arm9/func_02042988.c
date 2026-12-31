#include "types.h"
#include "arm9_ca.h"

extern void sub_0203e9dc(void);

void func_arm9_02042988(u8 *p)
{
    u8 *q;
    q = sub_02082320((char *)sub_0203e9dc, 0xf000);
    *(s32 *)(q + 0x1c) = 0;
    *(s32 *)(q + 0x20) = 0;
    *(s16 *)(q + 0x6c) = 4;
    *(s16 *)(q + 0x68) = -(*(s16 *)(q + 0x6c) << 2);
    *(s16 *)(q + 0x6a) = 0;
    q[0x6e] = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
