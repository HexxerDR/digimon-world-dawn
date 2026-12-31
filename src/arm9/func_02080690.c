#include "types.h"

extern void sub_020074a4(s32, s32, s32);

void func_arm9_02080690(void) {
    sub_020074a4(0xc0, 0x7000000, 0x400);
    sub_020074a4(0, 0x5000200, 0x200);
    sub_020074a4(0xc0, 0x7000400, 0x400);
    sub_020074a4(0, 0x5000600, 0x200);
}
