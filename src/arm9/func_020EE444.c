#include "types.h"

extern void func_arm9_0200D5A4(s32);
extern void sub_0204bf38(void);
extern void func_arm9_02080A80(void);
extern void func_arm9_02080A9C(s32);
extern void sub_02081110(void);
extern void func_arm9_0208112C(s32);
extern u8 *sub_02082320(char *, s32);
extern void func_arm9_020EE4A8(void);
extern void func_arm9_020EE4FC(void);
extern u16 g_arm9_0214C324;

void func_arm9_020EE444(void)
{
    u8 *t;

    func_arm9_0200D5A4(0);
    sub_0204bf38();
    func_arm9_02080A80();
    func_arm9_02080A9C(1);
    sub_02081110();
    func_arm9_0208112C(1);
    t = sub_02082320((char *)func_arm9_020EE4A8, 0x130);
    *(void **)(t + 0x10) = (void *)func_arm9_020EE4FC;
    *(u16 *)(t + 0x1c) = 8;
    g_arm9_0214C324 |= 8;
}
