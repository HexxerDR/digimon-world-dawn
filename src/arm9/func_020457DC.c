#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0214AFF8[];
extern void sub_0204BECC(s32);
extern void func_arm9_0203E960(s32, s32);

void func_arm9_020457DC(u8 *p)
{
    sub_0204BECC(((s16 *)g_arm9_0214AFF8)[5]);
    func_arm9_0203E960(*(u16 *)(p + 2) & 0xff, 8);
    func_arm9_0203EC50((s32)p);
}
