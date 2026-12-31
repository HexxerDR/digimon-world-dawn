#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_0208245c(void);
extern s32 func_arm9_0202DE1C(void);
extern void sub_0203e8ec(s32, s16);
extern void sub_0203ebc4(u8);
extern void func_arm9_0203D524(void);
extern void sub_020537b4(s32);

void func_arm9_02044E64(void)
{
    u8 *p = sub_0208245c();
    s32 v = func_arm9_0202DE1C();
    if (v == 0x270f) {
        v = -1;
    }
    sub_0203e8ec(-0x7fed, v);
    sub_0203ebc4(p[0x68]);
    func_arm9_0203D524();
    sub_020537b4(0x15);
}
