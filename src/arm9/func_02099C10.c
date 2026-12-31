#include "types.h"

// template: DWCi_Http_Yield / DWCi_Http_CheckAbort (newer DWC), reshaped to the ROM listing
void sub_02006ee0(u8 *p);
void sub_0208f2dc(u8 *p, s32 n);
void func_arm9_02005B98(u8 *p);
void sub_02005b28(u8 *p);
void sub_02004b48(s32 n);

s32 func_arm9_02099C10(u8 *self)
{
    if (*(s32 *)(self + 0x1000 + 0x12c) == 1) {
        sub_02006ee0(self + 0x19d0);
        sub_0208f2dc(self + 0x19d0, 0x20);
    }
    func_arm9_02005B98(self + 0x1bf4);
    if (*(s32 *)(self + 0x1000 + 0xc0c) == 1) {
        sub_02005b28(self + 0x1bf4);
        return 0;
    }
    sub_02005b28(self + 0x1bf4);
    sub_02004b48(10);
    return 1;
}
