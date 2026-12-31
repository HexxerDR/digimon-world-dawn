#include "types.h"
#include "arm9_j.h"

extern s32 sub_02049800(u8 *);
extern void sub_0202a610(s32);
extern void sub_022A5690(s32, u16);

void func_arm9_02046054(u8 *p)
{
    u16 v;
    v = sub_02049800(p);
    sub_0202a610(0xf);
    sub_022A5690(*(u16 *)(p + 2) & 0xff, v);
    func_arm9_0203EC50((s32)p);
}
