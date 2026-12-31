#include "types.h"
#include "arm9_ca.h"

void func_arm9_0203DBBC(s16 a, s32 v)
{
    s32 n = 1;
    s16 t = v;
    while (t / 10 > 0) {
        t /= 10;
        n++;
    }
    sub_0203dbac(a, v, n);
}
