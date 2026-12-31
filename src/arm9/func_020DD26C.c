#include "types.h"
#include "arm9_cb.h"

extern void sub_020dbe38(void);
extern void func_arm9_020DD2C4(void);
extern void func_arm9_020DD2D0(void);
extern void func_arm9_020DD2DC(void);
extern s32 g_arm9_021FA87C[];

void func_arm9_020DD26C(void)
{
    u8 *p;
    sub_020dbe38();
    p = sub_02082320((char *)func_arm9_020DD2C4, 0x400);
    *(s32 *)(p + 0x10) = (s32)func_arm9_020DD2DC;
    g_arm9_021FA87C[0] = sub_020824b8(p);
    p = sub_02082320((char *)func_arm9_020DD2D0, 0xf007);
    g_arm9_021FA87C[1] = sub_020824b8(p);
}
