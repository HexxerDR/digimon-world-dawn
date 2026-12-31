#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049880(void);
u16 sub_0203e6cc(s32, s32);
void func_arm9_0203E960(s32 a, s32 b);
extern u8 g_arm9_0214AFF8[];

void func_arm9_02042434(u8 *p)
{
    s32 v;
    v = sub_0203e6cc(*(s32 *)(g_arm9_0214AFF8 + 0x1c) + func_arm9_02049880(), 0);
    if (*(u16 *)(p + 2) >= v) {
        return;
    }
    func_arm9_0203E960((u8)v, 1);
}
