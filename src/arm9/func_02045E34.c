#include "types.h"
#include "arm9_ca.h"

extern void func_02204968(void);
extern void func_arm9_0202EA98(s32 a);
extern void sub_02066d24(u16);
extern void sub_02066ca4(u16);
extern void func_arm9_0203D524(void);

void func_arm9_02045E34(void)
{
    func_02204968();
    func_arm9_0202EA98(0xc2c);
    func_arm9_0202EA98(0xc2d);
    func_arm9_0202EA98(0xc21);
    sub_02066d24(0);
    sub_02066ca4(1);
    sub_02066ca4(2);
    sub_02066ca4(3);
    func_arm9_0203D524();
}
