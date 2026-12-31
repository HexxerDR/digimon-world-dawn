#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];
extern void func_022033B0(void);

void func_arm9_02042AF8(u8 *o)
{
    if (sub_0204cf78(-1) == 0) {
        if (g_arm9_0214AFF8[5] == 0) return;
        g_arm9_0214AFF8[5] = 0;
        func_022033B0();
        return;
    }
    *(s32 *)(o + 0x18) = *(s32 *)(o + 0x18) - 2;
    func_arm9_0203EC50(o);
}
