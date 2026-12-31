#include "types.h"
#include "arm9_d.h"

extern void sub_0204cd5c(s32, s32, u16, s16, s16);
extern void sub_0204cdb4(s32, s32, u16, s16, s16);

void func_arm9_020CCA80(s32 f, u16 b, s32 c)
{
    if (c < 1 || c > 0x1f) {
        c = 0x1f;
    }
    if (f != 0) {
        sub_0204cd5c(0, 0x100, b, 0, c);
        sub_0204cd5c(0x100, 0x800, b, 0, c);
        sub_0204cd5c(0x900, 0x100, b, 0, c);
        sub_0204cd5c(0xa00, 0x800, b, 0, c);
    } else {
        sub_0204cdb4(0, 0x100, b, 0, c);
        sub_0204cdb4(0x100, 0x800, b, 0, c);
        sub_0204cdb4(0x900, 0x100, b, 0, c);
        sub_0204cdb4(0xa00, 0x800, b, 0, c);
    }
}
