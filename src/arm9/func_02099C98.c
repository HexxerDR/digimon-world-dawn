#include "types.h"

void func_arm9_02005B98(u8 *p);
void sub_02005b28(u8 *p);
void sub_02004ed4(u8 *p);

void func_arm9_02099C98(u8 *self)
{
    if (*(u8 *)(self + 0x1000) != 0xff) {
        return;
    }
    func_arm9_02005B98(self + 0x1bf4);
    *(s32 *)(self + 0x1000 + 0xc0c) = 1;
    sub_02005b28(self + 0x1bf4);
    if (*(s32 *)(self + 0x1000 + 0xba0) != 0) {
        sub_02004ed4(self + 0x1b34);
    }
}
