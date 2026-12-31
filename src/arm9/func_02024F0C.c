#include "types.h"
#include "arm9_lib9.h"

double func_arm9_02024F0C(double x, double y)
{
    *(u32 *)((u8 *)&x + 4) = (*(u32 *)((u8 *)&x + 4) & 0x7FFFFFFF) | (*(u32 *)((u8 *)&y + 4) & 0x80000000);
    return x;
}
