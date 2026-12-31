#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0203E4F4(void);
void sub_020e0a40(s32);

void func_arm9_0204676C(void)
{
    u8 *p;
    p = func_arm9_0203E4F4();
    if (*(s32 *)(p + 0x24) != 0) {
        sub_020e0a40(*(s32 *)(p + 0x24));
        *(s32 *)(p + 0x24) = 0;
    }
    if (*(s32 *)(p + 0x28) == 0) {
        return;
    }
    sub_020e0a40(*(s32 *)(p + 0x28));
    *(s32 *)(p + 0x28) = 0;
}
