#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0203E4F4(void);
extern void func_02203778(void *);
extern void sub_0202eb48(void);

void func_arm9_0203F42C(void *a)
{
    u8 *p = func_arm9_0203E4F4();
    func_02203778(a);
    sub_0202eb48();
    func_arm9_0202EA00(0xc1d);
    func_arm9_0202EA00(0xc1f);
    func_arm9_0202EA00(0xc2c);
    *(u16 *)(p + 0x30) = 0;
    func_arm9_0203EC50(a);
}
