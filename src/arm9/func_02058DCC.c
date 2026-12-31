#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02058E64(void);
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);

s32 func_arm9_02058DCC(void)
{
    u32 *p;
    p = (u32 *)func_arm9_02058E64();
    if (p != 0) {
        if ((p[0] & 0x80000000) != 0) {
            sub_0207ad14(p[3] - 0x80);
            p[0] &= ~1;
            return 1;
        }
        sub_0207ac54(p[3]);
        p[0] &= ~1;
        return 1;
    }
    return 0;
}
