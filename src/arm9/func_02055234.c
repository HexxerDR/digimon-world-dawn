#include "types.h"
#include "arm9_ca.h"

extern u32 func_arm9_02032AE4(u32);
extern u32 sub_02053e6c(u32);
extern void sub_02055278(s32, u32, u32);

void func_arm9_02055234(s32 a, u32 b, u32 c)
{
    if (a == 0) {
        c = func_arm9_02032AE4(b);
    } else if (a == 2) {
        c = sub_02053e6c(b);
    }
    sub_02055278(a, b, c);
}
