#include "types.h"

void sub_0209bd70(void);
s32 sub_0209bb9c(void);
u32 sub_02093e40(void);
void sub_0209b864(s32, u32);
void sub_0209bc44(void);

s32 func_arm9_0209BB38(void)
{
    s32 unused;
    u32 t;

    sub_0209bd70();
    if (sub_0209bb9c() != 0) {
        t = sub_02093e40();
        if (t > 0x63) {
            t = 0x63;
        }
        sub_0209b864(8, 0xffff2d10 - t);
        sub_0209bc44();
        return 1;
    }
    return 0;
}
