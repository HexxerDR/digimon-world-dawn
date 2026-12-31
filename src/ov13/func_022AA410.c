#include "types.h"
#include "ov13_m.h"

u32 *sub_02032b4c(s32);
s32 sub_02034698(s32);
s32 func_ov13_022AA464(s32);

s32 func_ov13_022AA410(void)
{
    s32 i = 0;
    do {
        s32 v = *sub_02032b4c(i);
        if (v != 0) {
            s32 a = sub_02034698(i);
            s32 b = func_ov13_022AA464(v);
            if (a + b > 4) {
                return 1;
            }
        }
        i++;
    } while (i < 0x28);
    return 0;
}
