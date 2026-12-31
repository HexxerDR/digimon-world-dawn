#include "types.h"
#include "ov07_i.h"

s32 func_0202CBC4(void);
void func_0202CB34(void);

void func_ov07_02291F90(u8 *p, u16 a, u16 b)
{
    s32 r;
    r = func_0202CBC4();
    switch (r) {
    case 0:
        func_0202CB34();
        *(u16 *)(p + 0x2a) = a;
        return;
    case 1:
        func_0202CB34();
        *(u16 *)(p + 0x2a) = b;
        return;
    default:
        return;
    }
}
