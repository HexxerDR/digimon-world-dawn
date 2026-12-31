#include "types.h"

extern s32 sub_0200f390(void);
extern void sub_02029d8c(s32);
extern void sub_0200eb18(void);
extern void sub_0200f3a4(s32, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_arm9_0202A4E8(s32 a, s32 b, s32 c)
{
    u8 r = sub_0200f390();
    if (r != 2) {
        return 5;
    }
    sub_02029d8c(r);
    sub_0200eb18();
    sub_0200f3a4(b, a, c, 0, 0, 1, 7, 10, 2);
    return 0;
}
