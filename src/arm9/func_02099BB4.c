#include "types.h"

// template: DWCi_Http_InitCpsSocket (newer DWC), reshaped to the ROM listing
void sub_02007528(void *p, u8 v, s32 n);
void sub_0208773c(void *p);

void func_arm9_02099BB4(u8 *self)
{
    sub_02007528(self + 0x1134, 0, 0x64);
    *(s32 *)(self + 0x1170) = 0xb68;
    *(s32 *)(self + 0x1174) = *(s32 *)(self + 0x19c8);
    *(s32 *)(self + 0x117c) = 0x5ea;
    *(s32 *)(self + 0x1180) = *(s32 *)(self + 0x19cc);
    sub_0208773c(self + 0x1134);
}
