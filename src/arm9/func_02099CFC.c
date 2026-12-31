#include "types.h"

void sub_02005c24(u8 *p);
s32 sub_02004ec0(u8 *p);
void sub_02005104(u8 *a, void *cb, u8 *b, u8 *c, s32 d, s32 e);
void sub_02004db8(u8 *p);
void sub_02099770(void);
extern s32 data_021F5028[];

void func_arm9_02099CFC(u8 *self, s32 arg)
{
    *(s32 *)(self + 0x1000 + 0xc0c) = 0;
    sub_02005c24(self + 0x1bf4);
    sub_02005c24(self + 0x1a14);
    if (*(s32 *)(self + 0x1000 + 0x18) == 1) {
        data_021F5028[0] = 1;
    } else {
        data_021F5028[0] = 0;
    }
    if (*(s32 *)(self + 0x1000 + 0xba0) != 0) {
        if (sub_02004ec0(self + 0x1b34) == 0) {
            return;
        }
    }
    sub_02005104(self + 0x1b34, (void *)sub_02099770, self, self + 0x1000, 0x1000, arg);
    sub_02004db8(self + 0x1b34);
}
