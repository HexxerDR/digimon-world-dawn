#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];
extern s32 sub_0204cf8c(s32);
extern void func_arm9_022034D0(void);

void func_arm9_02042B4C(u8 *o)
{
    if (sub_0204cf8c(-1) == 0) {
        if (g_arm9_0214AFF8[3] == 0) return;
        g_arm9_0214AFF8[3] = 0;
        func_arm9_022034D0();
        return;
    }
    *(s32 *)(o + 0x18) = *(s32 *)(o + 0x18) - 2;
    func_arm9_0203EC50(o);
}
