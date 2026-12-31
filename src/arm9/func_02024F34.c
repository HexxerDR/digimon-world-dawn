#include "types.h"
#include "arm9_lib9.h"

double func_arm9_02024F34(double x)
{
    *(u32 *)((u8 *)&x + 4) &= 0x7FFFFFFF;
    return x;
}
