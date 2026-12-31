#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0203E4F4(void);
extern s32 sub_020cd158(void);
extern s32 sub_020cd308(u8 *);
extern void sub_02058898(s32, s32, s32, u8 *);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_0203e8ec(s32, s16);

void func_arm9_02047C94(u8 *p)
{
    u8 *q = func_arm9_0203E4F4();
    func_arm9_0203E908(-0x7fdf);
    sub_020cd308((u8 *)sub_020cd158());
    sub_0201A154(q + 0x3a, 0xffff, 0x20);
    sub_02058898(3, 0, 8, q + 0x3a);
    sub_02058854();
    sub_020588d4(8, 0);
    sub_0203e8ec(-0x7fee, 0x13);
    sub_0203e8ec(-0x7fe0, 0xe);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
