#include "types.h"

extern u8 *data_021F5000;
extern u8 *data_021F4FF4;
extern void sub_02093D28(s32 a, u8 *b, s32 c);

void func_arm9_02093A80(void) {
    sub_02093D28(8, data_021F5000, 0xc);
    sub_02093D28(0x10, data_021F4FF4, 0xd18);
}
