#include "types.h"
#include "arm9_ca.h"

extern void sub_02058898(s32, s32, s32, u8 *);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_0203e8ec(s32, s16);
extern u8 g_arm9_02135A00[];

void func_arm9_02047C2C(u8 *o)
{
    sub_02058898(0, 0, 5, g_arm9_02135A00);
    sub_02058854();
    sub_020588d4(8, 0);
    sub_0203e8ec(0xffff8012, 0x13);
    sub_0203e8ec(0xffff8020, 0xe);
    sub_0203e950(*(u16 *)(o + 2));
    func_arm9_0203EC50(o);
}
