#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0203E4F4(void);
void func_arm9_0202EA00(s32 a);

void func_arm9_0203EC28(u32 param_1)
{
    u8 *p;

    if (param_1 > 0x120) {
        return;
    }
    p = func_arm9_0203E4F4();
    *(s16 *)(p + 0x5c) = (s16)param_1;
    func_arm9_0202EA00(0xc4c);
}
