#include "types.h"

extern u8 *sub_020e3f18(void);
extern u8 *sub_020dc3ac(void);
extern u8 *sub_020d9d14(void);
extern void sub_020075bc(u8 *, void *, s32);

void func_arm9_020E3F3C(void)
{
    u8 *p = sub_020e3f18();
    u8 *d;
    if (p == 0) {
        return;
    }
    d = sub_020dc3ac();
    sub_020075bc(d, sub_020d9d14(), 0x3d6c);
    *(s32 *)sub_020d9d14() = 1;
    *(s32 *)(p + 0x28) = 1;
}
