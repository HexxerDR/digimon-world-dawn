#include "types.h"
#include "arm9_j.h"

void sub_0203e7d4(u8);
void func_arm9_0203EC50(s32);

void func_arm9_0203F2C8(u8 *p)
{
    if (*(s16 *)(p + 0x24) != -1) {
        *(s32 *)(p + 0x18) -= 2;
    } else {
        sub_0203e7d4(*(u16 *)(p + 2) & 0xff);
    }
    func_arm9_0203EC50((s32)p);
}
