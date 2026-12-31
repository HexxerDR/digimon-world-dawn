#include "types.h"

void func_02004B48(s32 a, s32 b, s32 c);

// Thumb tail-call thunk to the ARM function 0x02004B48 (three arguments passed through; inside the list extent of 0x0222A3F8).
void func_ov03_0222A428(s32 a, s32 b, s32 c)
{
    func_02004B48(a, b, c);
}

