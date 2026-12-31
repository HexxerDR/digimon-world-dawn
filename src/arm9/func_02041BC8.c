#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(void);
extern s32 sub_0205ecc8(u16, s32);
extern s32 sub_0203d528(s32);
extern void sub_0203DB84(s16, u8 *);

void func_arm9_02041BC8(void)
{
    s32 r;
    s32 q;
    r = func_arm9_02049800();
    sub_0205ecc8((u16)r, -1);
    q = sub_0203d528(r);
    sub_0203DB84(0, (u8 *)q);
}
