#include "types.h"
#include "arm9_ca.h"

extern s32 sub_0203e924(u8);

void func_arm9_02042604(u8 *p)
{
    if (sub_0203e924(func_arm9_02049800((s32)p)) == 1) {
        return;
    }
    *(u8 **)(p + 0x18) = *(u8 **)(p + 0x18) - 4;
    func_arm9_0203EC50(p);
}
