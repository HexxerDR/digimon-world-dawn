#include "types.h"
#include "arm9_ca.h"

extern s32 sub_02034664(void);
extern void func_022A9FC4(u8);
extern void sub_020344e4(void);

void func_arm9_02046A64(u8 *a)
{
    if (sub_02034664() != 0) {
        sub_0202a610(0xb);
        func_022A9FC4(*(u16 *)(a + 2));
        sub_0203e950(*(u16 *)(a + 2));
        func_arm9_0203EC50(a);
        return;
    }
    sub_020344e4();
}
