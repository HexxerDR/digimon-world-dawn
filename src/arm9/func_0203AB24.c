#include "types.h"
#include "arm9_j.h"

extern u8 g_0213D914[];
extern u32 sub_0205adf0(s32);
extern void sub_0204e8b8(u32, s32, s32, s32);

void func_arm9_0203AB24(s32 a, s32 b)
{
    u32 h;
    g_0213D914[1] = (u8)a;
    h = sub_0205adf0(0x79);
    sub_0204e8b8(h, a, -1, b);
}
