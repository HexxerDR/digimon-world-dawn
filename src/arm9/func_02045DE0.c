#include "types.h"
#include "arm9_ca.h"

extern void func_02204954(void);
extern void func_arm9_0202EA98(s32);
extern void sub_02066d14(u16);
extern void sub_02066c94(u16);
extern void func_arm9_0203D524(void);

void func_arm9_02045DE0(void)
{
    func_02204954();
    func_arm9_0202EA98(0xc2c);
    func_arm9_0202EA98(0xc2d);
    func_arm9_0202EA98(0xc21);
    sub_02066d14(0);
    sub_02066c94(1);
    sub_02066c94(2);
    sub_02066c94(3);
    func_arm9_0203D524();
}
