#include "types.h"
#include "arm9_j.h"

extern void sub_0204c8ac(s32, s32, s32);
extern void sub_0202b404(s32);

void func_arm9_0205E828(s32 *p)
{
    sub_0204c8ac(0x31, 6, 0);
    if (p[0x13] == -1) {
        return;
    }
    sub_0202b404(p[0x13]);
    p[0x13] = -1;
}
