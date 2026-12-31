#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02032B4C(void);
extern u16 sub_02030528(s32);

void func_arm9_02046150(s32 *p)
{
    s32 i;
    u32 *q;
    u16 v;
    i = func_arm9_02049800((s32)p);
    func_arm9_02049800((s32)p);
    q = (u32 *)func_arm9_02032B4C();
    v = sub_02030528(*q);
    *(u16 *)((u8 *)p + i * 2 + 0x5c) = v;
}
