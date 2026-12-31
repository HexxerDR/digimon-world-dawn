#include "types.h"
#include "arm9_j.h"

void sub_0204c8ac(s32, s32, s32);
void sub_0202b404(s32);
void sub_0207ac54(s32);

void func_arm9_0205EA40(u8 *p)
{
    sub_0204c8ac(0x37, 5, 0);
    if (*(s32 *)(p + 0x4c) != -1) {
        sub_0202b404(*(s32 *)(p + 0x4c));
        *(s32 *)(p + 0x4c) = -1;
    }
    sub_0207ac54(*(s32 *)(p + 0x30));
}
