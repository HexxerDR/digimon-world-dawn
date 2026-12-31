#include "types.h"
#include "arm9_j.h"

void func_arm9_0203EC50(s32);

void func_arm9_02044828(u8 *p)
{
    if (*(u16 *)(p + 0x20) == 0xffff) {
        return;
    }
    *(s32 *)(p + 0x18) = *(s32 *)(p + 0x18) - 2;
    func_arm9_0203EC50((s32)p);
}
