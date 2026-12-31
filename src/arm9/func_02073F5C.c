#include "types.h"
#include "arm9_j.h"

extern s32 sub_02073f8c(s32);
extern void sub_022292f8(s8, s32);

void func_arm9_02073F5C(s32 a, s32 b)
{
    if (sub_02073f8c(a) == -1) {
        return;
    }
    sub_022292f8((s8)a, b);
}
