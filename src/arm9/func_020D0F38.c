#include "types.h"

extern u16 sub_0207a944(u16, s16, s32, u16, u16);
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);

void func_arm9_020D0F38(s32 a, u16 b, s16 c, s16 d, u16 e, u16 f)
{
    if (a != 0) {
        sub_0207a944(b, c, d, e, f);
        return;
    }
    sub_0207aaa8(b, c, d, e, f);
}
