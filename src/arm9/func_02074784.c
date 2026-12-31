#include "types.h"
#include "arm9_j.h"

extern u8 g_02180F84[];
extern s32 sub_0207d864(s32);
extern void sub_0207d83c(s32);

void func_arm9_02074784(void)
{
    if (sub_0207d864(9) != 0) {
        return;
    }
    sub_0207d83c(9);
    *(s32 *)(g_02180F84 + 0x1c) = 0;
}
