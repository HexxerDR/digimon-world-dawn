#include "types.h"

u32 sub_02093B38(void);
s32 sub_02093bb0(s32);
u32 func_arm9_02094C74(void);
u32 func_arm9_02094B38(void);

u32 func_arm9_02094D90(void)
{
    u32 r;

    r = sub_02093B38();
    sub_02093bb0(0x10);
    switch (r) {
    case 7:
        r = func_arm9_02094C74();
        break;
    case 8:
        r = func_arm9_02094B38();
        break;
    }
    return r;
}
