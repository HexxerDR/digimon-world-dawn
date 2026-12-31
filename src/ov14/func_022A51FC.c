#include "types.h"
#include "ov14_z.h"

void func_ov14_022A51FC(u8 *p)
{
    s32 iVar1 = sub_02034604(*(s32 *)(p + 0x24));
    s32 iVar2 = *(s32 *)(p + 0x28);
    if (iVar1 == 0) {
        if (iVar2 >= 0) {
            sub_0207c1b4(iVar2, 0x10);
        }
        if (p[0x2c] == 0xff) {
            return;
        }
        sub_0204fbf8(p[0x2c], 0, 0x3e7);
        return;
    }
    if (iVar2 >= 0) {
        sub_0207c284(iVar2, 0x10);
        sub_0207d47c(*(s32 *)(p + 0x28));
    }
    if (p[0x2c] == 0xff) {
        return;
    }
    sub_0204fbf8(p[0x2c], 0, 3);
}
