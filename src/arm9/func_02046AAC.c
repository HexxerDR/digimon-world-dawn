#include "types.h"

extern s32 func_arm9_0202EAFC(s16);
extern u8 *func_arm9_0203E4F4(void);
extern void sub_0202a610(s32);
extern void func_022A9E74(u8, u16);
extern void func_arm9_0202EA98(s32);
extern void sub_0203e950(u8);
extern void func_arm9_0203EC50(void *);

void func_arm9_02046AAC(u8 *p)
{
    u8 *q;
    if (func_arm9_0202EAFC(0xc4c) == 0) {
        return;
    }
    q = func_arm9_0203E4F4();
    sub_0202a610(0xb);
    func_022A9E74(*(u16 *)(p + 2), *(u16 *)(q + 0x5c));
    func_arm9_0202EA98(0xc4c);
    *(u16 *)(q + 0x5c) = 0xffff;
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
