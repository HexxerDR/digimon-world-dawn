#include "types.h"
#include "arm9_lib9.h"

extern long long sub_02025114(s32, s32, s32 *);
extern void sub_020251d0(long long, s32);

void func_arm9_02026ADC(s32 a, s32 b, s32 c)
{
    s32 v;
    long long r = sub_02025114(a, b, &v);
    v += c;
    sub_020251d0(r, v);
}
