#include "types.h"
#include "arm9_j.h"

extern void sub_0202bbec(s16, s32);
extern void sub_020823e8(s32);

void func_arm9_0202B404(s32 p)
{
    s32 i;
    for (i = 0; i < 0x20; i++) {
        sub_0202bbec((s16)i, p);
    }
    sub_020823e8(p);
}
