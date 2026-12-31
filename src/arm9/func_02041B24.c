#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(s32);
extern void sub_0202a610(s32);
extern void sub_022a4ca0(u8, s32);
extern void func_arm9_0203EC50(s32);

void func_arm9_02041B24(s32 p)
{
    s32 r;
    r = func_arm9_02049800(p);
    sub_0202a610(0xf);
    sub_022a4ca0((u8)*(u16 *)((u8 *)p + 2), r);
    func_arm9_0203EC50(p);
}
