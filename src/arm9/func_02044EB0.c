#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0203E4F4(void);
extern void func_02286BD8(s32);
extern void sub_0203e534(void);
extern u8 g_arm9_0218A4A0[];

void func_arm9_02044EB0(u8 *o)
{
    s32 x = func_arm9_02049800((s32)o);
    u8 *p = func_arm9_0203E4F4();
    if (*(s32 *)(g_arm9_0218A4A0 + 0x60) == -1 && *(s32 *)(p + 0x2c) == 0) {
        sub_0202a610(3);
        func_02286BD8(x);
        sub_0203e534();
        func_arm9_0203EC50(o);
    }
}
