#include "types.h"
#include "arm9_ca.h"

extern u32 func_arm9_02032AE4(s32);
extern u32 sub_02053e6c(u32);
extern void sub_02054e8c(s32, s32, u32, s32);

void func_arm9_02054E40(s32 a, s32 b, s32 c)
{
    u32 r;
    if (a == 0) {
        r = func_arm9_02032AE4(b);
    } else {
        r = c;
        if (a == 2) {
            r = sub_02053e6c(b);
        }
    }
    sub_02054e8c(a, b, r, c);
}
